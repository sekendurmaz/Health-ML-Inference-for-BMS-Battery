cmake_minimum_required(VERSION 3.10)

# Proje Adı ve Versiyonu
project(EdgeInferCpp VERSION 1.0)

# C++ Standardı: C++17 kullanacağız (Modern C++ özellikleri için)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Derleme Ayarları (Compiler Flags)
# -Wall -Wextra: Derleyici bize olası hataları söylesin (Warning).
add_compile_options(-Wall -Wextra)

# Başlık Dosyaları (Header Files)
# include/ klasörünü derleyiciye tanıtıyoruz.
include_directories(include)

# Kaynak Dosyalar (Source Files)
# src/ klasöründeki tüm .cpp dosyalarını bul.
file(GLOB SOURCES "src/*.cpp")

# Çalıştırılabilir Dosya (Executable)
# main.cpp ve diğer kaynak dosyaları derleyip 'EdgeInferApp' adında bir program oluştur.
add_executable(EdgeInferApp src/main.cpp ${SOURCES})
