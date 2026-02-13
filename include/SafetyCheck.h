#ifndef SAFETY_CHECK_H
#define SAFETY_CHECK_H

#include <iostream>
#include <string>


// Durum Kodları (Enum)
enum class BatteryStatus { NORMAL, WARNING, CRITICAL };

class SafetyCheck {
public:
  // Yapıcı Fonksiyon (Constructor) - Eşikleri belirliyoruz
  // Varsayılan değerler: Max Gerilim 4.2V, Min Gerilim 2.5V, Max Sıcaklık 45
  // derece, Kritik Sıcaklık 60 derece
  SafetyCheck(float max_voltage = 4.2f, float min_voltage = 2.5f,
              float max_temp_warning = 45.0f, float max_temp_critical = 60.0f);

  // Ana kontrol fonksiyonu
  BatteryStatus check(float voltage, float current, float temperature);

  // Yardımcı fonksiyon: Durumu yazıya çevirir (Ekrana basmak için)
  std::string statusToString(BatteryStatus status);

private:
  float max_voltage_;
  float min_voltage_;
  float max_temp_warning_;
  float max_temp_critical_;
};

#endif // SAFETY_CHECK_H
