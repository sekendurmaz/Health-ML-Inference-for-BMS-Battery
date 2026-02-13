#include "SafetyCheck.h"

// Başlangıç değerlerini atıyoruz (Constructor Implementation)
SafetyCheck::SafetyCheck(float max_voltage, float min_voltage,
                         float max_temp_warning, float max_temp_critical)
    : max_voltage_(max_voltage), min_voltage_(min_voltage),
      max_temp_warning_(max_temp_warning),
      max_temp_critical_(max_temp_critical) {}

BatteryStatus SafetyCheck::check(float voltage, float current,
                                 float temperature) {
  // 1. Kritik Sıcaklık Kontrolü (En önemli güvenlik kuralı)
  if (temperature >= max_temp_critical_) {
    std::cerr << "!!! KRITIK SICAKLIK !!! (" << temperature << "C)"
              << std::endl;
    return BatteryStatus::CRITICAL;
  }

  // 2. Voltaj Limit Kontrolü
  if (voltage > max_voltage_ || voltage < min_voltage_) {
    std::cerr << "!!! KRITIK VOLTAJ !!! (" << voltage << "V)" << std::endl;
    return BatteryStatus::CRITICAL;
  }

  // 3. Uyarı Seviyesi Kontrolü (Dikkat Dağıtıcı ama Acil Değil)
  if (temperature >= max_temp_warning_) {
    // Uyarı mesajı basmıyoruz ki loglar şişmesin, sadece durum döndürüyoruz.
    return BatteryStatus::WARNING;
  }

  // Her şey yolunda
  return BatteryStatus::NORMAL;
}

std::string SafetyCheck::statusToString(BatteryStatus status) {
  switch (status) {
  case BatteryStatus::NORMAL:
    return "NORMAL";
  case BatteryStatus::WARNING:
    return "WARNING";
  case BatteryStatus::CRITICAL:
    return "CRITICAL";
  default:
    return "UNKNOWN";
  }
}
