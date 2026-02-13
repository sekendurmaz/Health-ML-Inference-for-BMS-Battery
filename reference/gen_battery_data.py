import numpy as np
import pandas as pd
import os

# Ayarlar
NUM_CYCLES = 1000
OUTPUT_DIR = "/app/data"

if not os.path.exists(OUTPUT_DIR):
    os.makedirs(OUTPUT_DIR)

def generate_cycle_data(cycle_id, soh, resistance, temp_base, fault_type="none"):
    """
    Bir şarj/deşarj döngüsü için simüle edilmiş sensör verisi üretir.
    Saniyede 1 ölçüm (yaklaşık 3600 point).
    """
    time = np.arange(0, 3600, 1) # 1 saatlik şarj
    
    # Voltaj Eğrisi (Li-ion şarj karakteristiği: CC-CV)
    # Basitçe 3.0V -> 4.2V yükseliş
    voltage = 3.0 + (1.2 * (1 - np.exp(-time / 1000)))
    
    # Akım (Constant Current - CC)
    current = np.ones_like(time) * 2.0 # 2 Amper şarj
    
    # Sıcaklık (Ortam + Isınma)
    # Direnç arttıkça ısınma artar (I^2 * R)
    temp_rise = (current ** 2) * resistance * 0.1
    temp = temp_base + temp_rise + np.random.normal(0, 0.5, size=len(time))
    
    # HATA SENARYOLARI (Anlık)
    if fault_type == "overheat_spike" and cycle_id > 800:
        # Rastgele anlarda sıcaklık fırlaması
        spike_idx = np.random.randint(100, 3500)
        temp[spike_idx:spike_idx+50] += 40.0 # 65+ dereceye çıkar
        
    if fault_type == "voltage_drop" and cycle_id > 900:
        # Hücre ölümü
        drop_idx = np.random.randint(100, 3500)
        voltage[drop_idx:] = 2.5 # Kritik düşük
        
    return voltage, current, temp

def scenario_normal():
    print("Senaryo 1: Normal Yaşlanma oluşturuluyor...")
    data = []
    soh = 100.0
    resistance = 0.05 # ohm
    
    for c in range(NUM_CYCLES):
        # Her döngüde %0.02 kayıp (1000 döngüde %80'e düşer)
        soh -= 0.02
        resistance += 0.00001
        
        # Sadece özet veriyi kaydedelim (CSV boyutu şişmesin diye)
        # Gerçekte her saniyeyi kaydederdik ama C++ simülasyonu için "Cycle Summary" yeterli.
        data.append({
            "cycle": c,
            "soh": soh,
            "resistance": resistance,
            "avg_temp": 25.0 + (resistance * 10), # Direnç arttıkça ortalama sıcaklık artar
            "charge_time": 3600 + (100-soh)*10 # SOH düştükçe şarj süresi uzar/kısalır (kimyaya göre değişir)
        })
        
    pd.DataFrame(data).to_csv(f"{OUTPUT_DIR}/battery_normal.csv", index=False)

def scenario_hidden_anomaly():
    print("Senaryo 2: Gizli Anomali (Hidden) oluşturuluyor...")
    # SOH normal görünüyor AMA Direnç ve Sıcaklık Varyansı artıyor.
    data = []
    soh = 100.0
    resistance = 0.05
    
    for c in range(NUM_CYCLES):
        soh -= 0.02 # SOH normal azalıyor
        
        if c > 300: # 300. döngüden sonra "Gizli" bozulma başlar
            resistance += 0.00005 # Direnç HIZLI artıyor (Normalin 5 katı)
        else:
            resistance += 0.00001
            
        data.append({
            "cycle": c,
            "soh": soh,
            "resistance": resistance,
            "avg_temp": 25.0 + (resistance * 10),
            "charge_time": 3600
        })
        
    pd.DataFrame(data).to_csv(f"{OUTPUT_DIR}/battery_hidden.csv", index=False)

def scenario_critical_failure():
    print("Senaryo 3: Kritik Hata (Critical) oluşturuluyor...")
    # 600. döngüde aniden ölen batarya
    data = []
    soh = 100.0
    resistance = 0.05
    
    for c in range(NUM_CYCLES):
        if c > 600:
            soh -= 0.5 # ÇOK HIZLI ÖLÜM (Her döngüde %0.5 kayıp)
        else:
            soh -= 0.02
            
        data.append({
            "cycle": c,
            "soh": soh,
            "resistance": resistance,
            "avg_temp": 25.0,
            "charge_time": 3600
        })
        
    pd.DataFrame(data).to_csv(f"{OUTPUT_DIR}/battery_critical.csv", index=False)

if __name__ == "__main__":
    scenario_normal()
    scenario_hidden_anomaly()
    scenario_critical_failure()
    print("Tüm veriler 'data/' klasörüne kaydedildi.")
