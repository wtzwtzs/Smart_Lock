# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION 3.5)

file(MAKE_DIRECTORY
  "D:/0_MCU/ESP32/Espressif/frameworks/esp-idf-v5.3/components/bootloader/subproject"
  "D:/0_MCU/Stm32/Stm32 Project/05 ESP32/Smart_Lock/build/bootloader"
  "D:/0_MCU/Stm32/Stm32 Project/05 ESP32/Smart_Lock/build/bootloader-prefix"
  "D:/0_MCU/Stm32/Stm32 Project/05 ESP32/Smart_Lock/build/bootloader-prefix/tmp"
  "D:/0_MCU/Stm32/Stm32 Project/05 ESP32/Smart_Lock/build/bootloader-prefix/src/bootloader-stamp"
  "D:/0_MCU/Stm32/Stm32 Project/05 ESP32/Smart_Lock/build/bootloader-prefix/src"
  "D:/0_MCU/Stm32/Stm32 Project/05 ESP32/Smart_Lock/build/bootloader-prefix/src/bootloader-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "D:/0_MCU/Stm32/Stm32 Project/05 ESP32/Smart_Lock/build/bootloader-prefix/src/bootloader-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "D:/0_MCU/Stm32/Stm32 Project/05 ESP32/Smart_Lock/build/bootloader-prefix/src/bootloader-stamp${cfgdir}") # cfgdir has leading slash
endif()
