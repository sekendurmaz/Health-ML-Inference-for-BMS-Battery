#include "SafetyCheck.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>


// CSV Okuma Yardımcısı (Basit versiyon)
struct BatteryData {
  int cycle;
  float soh;
  float resistance;
  float temp;
  float charge_time;
};

std::vector<BatteryData> readCSV(const std::string &filename) {
  std::vector<BatteryData> data;
  std::ifstream file(filename);
  std::string line;

  // Başlık satırını atla
  std::getline(file, line);

  while (std::getline(file, line)) {
    std::stringstream ss(line);
    std::string item;
    BatteryData d;

    getline(ss, item, ',');
    d.cycle = std::stoi(item);
    getline(ss, item, ',');
    d.soh = std::stof(item);
    getline(ss, item, ',');
    d.resistance = std::stof(item); // Direnç kullanılmıyor ama okuyoruz
    getline(ss, item, ',');
    d.temp = std::stof(item);
    getline(ss, item, ',');
    d.charge_time = std::stof(item);

    data.push_back(d);
  }
  return data;
}

int main() {
  std::cout << "--- EdgeInfer-Cpp: Smart BMS Simulation Started ---"
            << std::endl;

  // 1. Güvenlik Modülünü Başlat (Layer 1)
  SafetyCheck safetySystem;

  // 2. Veriyi Yükle (Örn: Normal Senaryo)
  std::string dataPath = "../data/battery_normal.csv";
  std::cout << "Veri Yukleniyor: " << dataPath << std::endl;

  auto batteryLog = readCSV(dataPath);
  std::cout << "Toplam " << batteryLog.size() << " dongu verisi okundu."
            << std::endl;

  // 3. Simülasyon Döngüsü (Her satır bir batarya döngüsünü temsil eder)
  for (const auto &log : batteryLog) {
    // Her döngüde Layer 1 (Güvenlik) kontrolü yapalım
    // Voltaj 3.7V (Varsayım), Akım 2.0A (Varsayım), Sıcaklık CSV'den
    BatteryStatus status = safetySystem.check(3.7f, 2.0f, log.temp);

    if (status != BatteryStatus::NORMAL) {
      std::cout << "DONGU " << log.cycle
                << " ALARM: " << safetySystem.statusToString(status)
                << " (Temp: " << log.temp << "C)" << std::endl;
    }

    // Simülasyon çok hızlı akmasın diye her 100 döngüde bir bilgi verelim
    if (log.cycle % 100 == 0) {
      std::cout << "Dongu: " << log.cycle << " | SOH: %" << log.soh
                << " | Durum: " << safetySystem.statusToString(status)
                << std::endl;
    }
  }

  std::cout << "--- Simulasyon Bitti ---" << std::endl;
  return 0;
}
