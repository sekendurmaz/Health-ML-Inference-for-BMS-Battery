# 1. Base Image: Ubuntu (Linux ortamı)
# Neden? Çoğu gömülü SDK (Software Development Kit) Linux üzerinde en iyi çalışır.
FROM ubuntu:22.04

# 2. Paketlerin Güncellenmesi ve Kurulumu
# - build-essential: gcc, g++, make vb. derleyicileri içerir.
# - cmake: Projemizi yapılandırmak (build system) için.
# - python3: Veri simülasyonu ve referans modellerimizi çalıştırmak için.
# - git: Versiyon kontrolü için.
RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    python3 \
    python3-pip \
    git \
    && rm -rf /var/lib/apt/lists/*

# 3. Python Kütüphaneleri
# NumPy ve Scikit-learn'ü referans hesaplamalar için kuruyoruz.
RUN pip3 install numpy scikit-learn pandas matplotlib

# 4. Çalışma Klasörü
WORKDIR /app

# 5. Varsayılan Komut
# Konteyner başladığında bash kabuğunu aç.
CMD ["/bin/bash"]
