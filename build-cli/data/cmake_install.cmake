# Install script for directory: /home/oelyaz/Work/ART/data

# Set the install prefix
if(NOT DEFINED CMAKE_INSTALL_PREFIX)
  set(CMAKE_INSTALL_PREFIX "/home/oelyaz/Work/ART/build-cli/Release")
endif()
string(REGEX REPLACE "/$" "" CMAKE_INSTALL_PREFIX "${CMAKE_INSTALL_PREFIX}")

# Set the install configuration name.
if(NOT DEFINED CMAKE_INSTALL_CONFIG_NAME)
  if(BUILD_TYPE)
    string(REGEX REPLACE "^[^A-Za-z0-9_]+" ""
           CMAKE_INSTALL_CONFIG_NAME "${BUILD_TYPE}")
  else()
    set(CMAKE_INSTALL_CONFIG_NAME "Release")
  endif()
  message(STATUS "Install configuration: \"${CMAKE_INSTALL_CONFIG_NAME}\"")
endif()

# Set the component getting installed.
if(NOT CMAKE_INSTALL_COMPONENT)
  if(COMPONENT)
    message(STATUS "Install component: \"${COMPONENT}\"")
    set(CMAKE_INSTALL_COMPONENT "${COMPONENT}")
  else()
    set(CMAKE_INSTALL_COMPONENT)
  endif()
endif()

# Install shared libraries without execute permission?
if(NOT DEFINED CMAKE_INSTALL_SO_NO_EXE)
  set(CMAKE_INSTALL_SO_NO_EXE "1")
endif()

# Is this installation the result of a crosscompile?
if(NOT DEFINED CMAKE_CROSSCOMPILING)
  set(CMAKE_CROSSCOMPILING "FALSE")
endif()

# Set path to fallback-tool for dependency-resolution.
if(NOT DEFINED CMAKE_OBJDUMP)
  set(CMAKE_OBJDUMP "/usr/bin/objdump")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/./share/applications" TYPE FILE FILES "/home/oelyaz/Work/ART/build-cli/data/ART.desktop")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/./share/metainfo" TYPE FILE FILES "/home/oelyaz/Work/ART/data/us.pixls.art.ART.metainfo.xml")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/./share/icons/hicolor/16x16/apps" TYPE FILE RENAME "ART.png" FILES "/home/oelyaz/Work/ART/data/images/png/ART-logo-16.png")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/./share/icons/hicolor/24x24/apps" TYPE FILE RENAME "ART.png" FILES "/home/oelyaz/Work/ART/data/images/png/ART-logo-24.png")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/./share/icons/hicolor/48x48/apps" TYPE FILE RENAME "ART.png" FILES "/home/oelyaz/Work/ART/data/images/png/ART-logo-48.png")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/./share/icons/hicolor/128x128/apps" TYPE FILE RENAME "ART.png" FILES "/home/oelyaz/Work/ART/data/images/png/ART-logo-128.png")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/./share/icons/hicolor/256x256/apps" TYPE FILE RENAME "ART.png" FILES "/home/oelyaz/Work/ART/data/images/png/ART-logo-256.png")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "libart_data" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/./languages" TYPE FILE FILES
    "/home/oelyaz/Work/ART/data/languages/Catala"
    "/home/oelyaz/Work/ART/data/languages/Deutsch"
    "/home/oelyaz/Work/ART/data/languages/Espanol"
    "/home/oelyaz/Work/ART/data/languages/Francais"
    "/home/oelyaz/Work/ART/data/languages/Italiano"
    "/home/oelyaz/Work/ART/data/languages/Japanese"
    "/home/oelyaz/Work/ART/data/languages/Korean"
    "/home/oelyaz/Work/ART/data/languages/LICENSE"
    "/home/oelyaz/Work/ART/data/languages/Magyar"
    "/home/oelyaz/Work/ART/data/languages/Nederlands"
    "/home/oelyaz/Work/ART/data/languages/README"
    "/home/oelyaz/Work/ART/data/languages/default"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/./sounds" TYPE FILE FILES
    "/home/oelyaz/Work/ART/data/sounds/BatchComplete.wav"
    "/home/oelyaz/Work/ART/data/sounds/Empty.wav"
    "/home/oelyaz/Work/ART/data/sounds/ProcessComplete.wav"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "libart_data" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/./iccprofiles/input" TYPE FILE FILES
    "/home/oelyaz/Work/ART/data/iccprofiles/input/Canon EOS 20D.icc"
    "/home/oelyaz/Work/ART/data/iccprofiles/input/Canon EOS 40D.icc"
    "/home/oelyaz/Work/ART/data/iccprofiles/input/Canon EOS 450D.icc"
    "/home/oelyaz/Work/ART/data/iccprofiles/input/Canon EOS 550D.icc"
    "/home/oelyaz/Work/ART/data/iccprofiles/input/Canon EOS 5D.icc"
    "/home/oelyaz/Work/ART/data/iccprofiles/input/Canon EOS-1D Mark III.icc"
    "/home/oelyaz/Work/ART/data/iccprofiles/input/Canon PowerShot G10.icc"
    "/home/oelyaz/Work/ART/data/iccprofiles/input/Canon PowerShot G12.icc"
    "/home/oelyaz/Work/ART/data/iccprofiles/input/Nikon D200.icc"
    "/home/oelyaz/Work/ART/data/iccprofiles/input/Nikon D3000.icc"
    "/home/oelyaz/Work/ART/data/iccprofiles/input/Nikon D3100.icc"
    "/home/oelyaz/Work/ART/data/iccprofiles/input/Nikon D3S.icc"
    "/home/oelyaz/Work/ART/data/iccprofiles/input/Nikon D700.icc"
    "/home/oelyaz/Work/ART/data/iccprofiles/input/Nikon D7000.icc"
    "/home/oelyaz/Work/ART/data/iccprofiles/input/Olympus E-P2.icc"
    "/home/oelyaz/Work/ART/data/iccprofiles/input/Panasonic DMC-FZ150.icc"
    "/home/oelyaz/Work/ART/data/iccprofiles/input/Panasonic DMC-FZ35.icc"
    "/home/oelyaz/Work/ART/data/iccprofiles/input/Panasonic DMC-FZ38.icc"
    "/home/oelyaz/Work/ART/data/iccprofiles/input/Panasonic DMC-G1.icc"
    "/home/oelyaz/Work/ART/data/iccprofiles/input/Panasonic DMC-G3.icc"
    "/home/oelyaz/Work/ART/data/iccprofiles/input/Panasonic DMC-GH1.icc"
    "/home/oelyaz/Work/ART/data/iccprofiles/input/Panasonic DMC-GH2.icc"
    "/home/oelyaz/Work/ART/data/iccprofiles/input/Pentax K200D.icc"
    "/home/oelyaz/Work/ART/data/iccprofiles/input/Sony DSLR-A700.icc"
    "/home/oelyaz/Work/ART/data/iccprofiles/input/Sony DSLR-A900.icc"
    "/home/oelyaz/Work/ART/data/iccprofiles/input/Sony SLT-A55V.icc"
    "/home/oelyaz/Work/ART/data/iccprofiles/input/sd14-bl15-crop-matrix-gamma-wp10.icm"
    "/home/oelyaz/Work/ART/data/iccprofiles/input/sd14-bl15-crop-matrix-gamma-wp11.icm"
    "/home/oelyaz/Work/ART/data/iccprofiles/input/sd14-bl15-crop-matrix-gamma-wp12.icm"
    "/home/oelyaz/Work/ART/data/iccprofiles/input/sd1_merrill_cloudy8140-CROP-WP10.icm"
    "/home/oelyaz/Work/ART/data/iccprofiles/input/sd1_merrill_cloudy8140-CROP-WP11.icm"
    "/home/oelyaz/Work/ART/data/iccprofiles/input/sd1_merrill_sunny8161-crop-wp10.icm"
    "/home/oelyaz/Work/ART/data/iccprofiles/input/sd1_merrill_sunny8161-crop-wp11.icm"
    "/home/oelyaz/Work/ART/data/iccprofiles/input/sd1_merrill_tungsten8130-CROP-WP10.icm"
    "/home/oelyaz/Work/ART/data/iccprofiles/input/sd1_merrill_tungsten8130-CROP-WP11.icm"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "libart_data" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/./iccprofiles/output" TYPE FILE FILES
    "/home/oelyaz/Work/ART/data/iccprofiles/output/RTv2_Medium.icc"
    "/home/oelyaz/Work/ART/data/iccprofiles/output/RTv2_sRGB.icc"
    "/home/oelyaz/Work/ART/data/iccprofiles/output/RTv4_ACES-AP0.icc"
    "/home/oelyaz/Work/ART/data/iccprofiles/output/RTv4_DisplayP3.icc"
    "/home/oelyaz/Work/ART/data/iccprofiles/output/RTv4_Large.icc"
    "/home/oelyaz/Work/ART/data/iccprofiles/output/RTv4_Linear_Rec2020.icc"
    "/home/oelyaz/Work/ART/data/iccprofiles/output/RTv4_Linear_Rec709.icc"
    "/home/oelyaz/Work/ART/data/iccprofiles/output/RTv4_Medium.icc"
    "/home/oelyaz/Work/ART/data/iccprofiles/output/RTv4_Rec2020.icc"
    "/home/oelyaz/Work/ART/data/iccprofiles/output/RTv4_Rec2100_PQ.icc"
    "/home/oelyaz/Work/ART/data/iccprofiles/output/RTv4_sRGB.icc"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "libart_data" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/./dcpprofiles" TYPE FILE FILES
    "/home/oelyaz/Work/ART/data/dcpprofiles/CANON EOS 250D.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/CANON EOS 5D MARK IV.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/CANON EOS 6D.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/CANON EOS 800D.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/CANON EOS 90D.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/CANON EOS M50.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/CANON EOS M6 MARK II.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/CANON EOS R.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/CANON EOS R5.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/CANON EOS R6.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/CANON EOS RP.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/CANON EOS-1D X MARK III.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/CANON POWERSHOT G1 X MARK II.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/CANON POWERSHOT G5 X MARK II.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Canon EOS 100D.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Canon EOS 1300D.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Canon EOS 20D.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Canon EOS 400D.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Canon EOS 40D.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Canon EOS 450D.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Canon EOS 50D.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Canon EOS 550D.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Canon EOS 5D Mark II.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Canon EOS 5D Mark III.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Canon EOS 5D.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Canon EOS 600D.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Canon EOS 60D.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Canon EOS 650D.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Canon EOS 6D Mark II.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Canon EOS 7D Mark II.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Canon EOS 7D.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Canon EOS D60.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Canon EOS-1D Mark III.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Canon EOS-1Ds Mark II.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Canon PowerShot G10.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Canon PowerShot G12.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Canon PowerShot G7 X.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Canon PowerShot S110.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Canon PowerShot S120.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/FUJIFILM FinePix F600EXR.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/FUJIFILM GFX 100.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/FUJIFILM GFX 50R.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/FUJIFILM X-A5.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/FUJIFILM X-A7.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/FUJIFILM X-E3.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/FUJIFILM X-H1.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/FUJIFILM X-PRO3.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/FUJIFILM X-Pro2.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/FUJIFILM X-S1.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/FUJIFILM X-S10.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/FUJIFILM X-T1.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/FUJIFILM X-T10.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/FUJIFILM X-T2.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/FUJIFILM X-T20.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/FUJIFILM X-T3.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/FUJIFILM X-T30.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/FUJIFILM X-T4.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/FUJIFILM X100S.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/FUJIFILM X100T.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Fujifilm FinePix S9500.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Fujifilm X-E1.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Fujifilm X-E2.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/LG Mobile LG-H815.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Leaf Aptus 75.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/MINOLTA DYNAX 7D.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/NIKON COOLPIX P7800.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/NIKON D300.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/NIKON D3300.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/NIKON D50.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/NIKON D500.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/NIKON D5000.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/NIKON D5300.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/NIKON D5600.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/NIKON D600.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/NIKON D610.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/NIKON D700.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/NIKON D7000.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/NIKON D70s.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/NIKON D7100.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/NIKON D7200.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/NIKON D750.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/NIKON D7500.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/NIKON D80.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/NIKON D800.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/NIKON D800E.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/NIKON D810.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/NIKON D850.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/NIKON Z 5.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/NIKON Z 50.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/NIKON Z 6.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/NIKON Z 6_2.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/NIKON Z 7.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/NIKON Z 8.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/NIKON Z 9.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/NIKON Z F.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Nikon D200.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Nikon D3000.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Nikon D3100.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Nikon D3S.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Nikon D5100.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/OLYMPUS E-510.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/OLYMPUS E-M1.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/OLYMPUS E-M10.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/OLYMPUS E-M1MarkII.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/OLYMPUS E-M5MARKII.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Olympus E-1.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Olympus E-520.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Olympus E-M5.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Olympus E-P2.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Olympus XZ-1.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/PANASONIC DC-S5.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/PANASONIC DC-S5M2.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/PANASONIC DMC-LX100.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/PENTAX K-5 II.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/PENTAX K-5.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/PENTAX K-50.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/PENTAX K10D.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Panasonic DC-G9.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Panasonic DC-GX9.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Panasonic DC-S1.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Panasonic DC-TZ91.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Panasonic DMC-FZ1000.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Panasonic DMC-FZ150.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Panasonic DMC-FZ35.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Panasonic DMC-FZ38.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Panasonic DMC-G1.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Panasonic DMC-G3.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Panasonic DMC-G5.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Panasonic DMC-GH1.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Panasonic DMC-GH2.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Panasonic DMC-GX7.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Panasonic DMC-GX85.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Pentax K-r.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Pentax K200D.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/RICOH GR III.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/RICOH PENTAX K-1.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/RICOH PENTAX K-3.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/SONY DSC-RX100M6.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/SONY DSLR-A580.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/SONY ILCE-6000.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/SONY ILCE-6300.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/SONY ILCE-6400.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/SONY ILCE-6500.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/SONY ILCE-6600.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/SONY ILCE-7.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/SONY ILCE-7C.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/SONY ILCE-7M2.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/SONY ILCE-7M3.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/SONY ILCE-7M4.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/SONY ILCE-7RM3.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/SONY ILCE-7RM4.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/SONY ILCE-7SM3.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/SONY ILCE-9.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/SONY SLT-A99V.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Sony DSLR-A700.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Sony DSLR-A900.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Sony NEX-5N.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/Sony SLT-A55V.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/YI TECHNOLOGY M1.dcp"
    "/home/oelyaz/Work/ART/data/dcpprofiles/camera_model_aliases.json"
    "/home/oelyaz/Work/ART/data/dcpprofiles/samsung SM-G930V.dcp"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "libart_data" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/." TYPE FILE FILES "/home/oelyaz/Work/ART/data/cammatrices.json")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "libart_data" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/." TYPE FILE FILES "/home/oelyaz/Work/ART/data/dcraw.json")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "libart_data" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/." TYPE FILE FILES "/home/oelyaz/Work/ART/data/rt.json")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "libart_data" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/." TYPE FILE FILES "/home/oelyaz/Work/ART/data/wbpresets.json")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/." TYPE FILE PERMISSIONS OWNER_WRITE OWNER_READ GROUP_READ WORLD_READ RENAME "options" FILES "/home/oelyaz/Work/ART/data/options/options.lin")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "libart_data" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/." TYPE FILE FILES "/home/oelyaz/Work/ART/data/dynamicprofile.cfg")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "libart_data" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/." TYPE DIRECTORY FILES "/home/oelyaz/Work/ART/data/profiles" FILES_MATCHING REGEX "/[^/]*\\.arp$")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/." TYPE DIRECTORY FILES "/home/oelyaz/Work/ART/data/themes")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/./images" TYPE FILE FILES
    "/home/oelyaz/Work/ART/data/images/svg/add-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/add.svg"
    "/home/oelyaz/Work/ART/data/images/svg/aperture.svg"
    "/home/oelyaz/Work/ART/data/images/svg/area-shape-add.svg"
    "/home/oelyaz/Work/ART/data/images/svg/area-shape-draw-add.svg"
    "/home/oelyaz/Work/ART/data/images/svg/area-shape-draw.svg"
    "/home/oelyaz/Work/ART/data/images/svg/area-shape-gradient-add.svg"
    "/home/oelyaz/Work/ART/data/images/svg/area-shape-intersect.svg"
    "/home/oelyaz/Work/ART/data/images/svg/area-shape-polygon-add.svg"
    "/home/oelyaz/Work/ART/data/images/svg/area-shape-subtract.svg"
    "/home/oelyaz/Work/ART/data/images/svg/arrow-down-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/arrow-left-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/arrow-pointer.svg"
    "/home/oelyaz/Work/ART/data/images/svg/arrow-right-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/arrow-up-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/arrow-updown.svg"
    "/home/oelyaz/Work/ART/data/images/svg/arrow2-left.svg"
    "/home/oelyaz/Work/ART/data/images/svg/arrow2-right.svg"
    "/home/oelyaz/Work/ART/data/images/svg/atom.svg"
    "/home/oelyaz/Work/ART/data/images/svg/az-sort.svg"
    "/home/oelyaz/Work/ART/data/images/svg/bayer.svg"
    "/home/oelyaz/Work/ART/data/images/svg/beforeafter.svg"
    "/home/oelyaz/Work/ART/data/images/svg/bidirectional-arrow-horizontal-hicontrast.svg"
    "/home/oelyaz/Work/ART/data/images/svg/bidirectional-arrow-horizontal-prelight.svg"
    "/home/oelyaz/Work/ART/data/images/svg/bidirectional-arrow-vertical-hicontrast.svg"
    "/home/oelyaz/Work/ART/data/images/svg/bidirectional-arrow-vertical-prelight.svg"
    "/home/oelyaz/Work/ART/data/images/svg/box.svg"
    "/home/oelyaz/Work/ART/data/images/svg/brush.svg"
    "/home/oelyaz/Work/ART/data/images/svg/cancel-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/cancel.svg"
    "/home/oelyaz/Work/ART/data/images/svg/circle-black-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/circle-blue-green-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/circle-blue-red-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/circle-blue-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/circle-blue-yellow-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/circle-bluecyan-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/circle-bluepurple-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/circle-cyan-red-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/circle-cyan-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/circle-darkgray-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/circle-dot-big.svg"
    "/home/oelyaz/Work/ART/data/images/svg/circle-empty-blue-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/circle-empty-darkgray-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/circle-empty-gray-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/circle-empty-green-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/circle-empty-purple-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/circle-empty-red-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/circle-empty-yellow-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/circle-gray-blue-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/circle-gray-green-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/circle-gray-red-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/circle-gray-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/circle-green-blue-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/circle-green-red-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/circle-green-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/circle-greencyan-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/circle-greenyellow-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/circle-magenta-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/circle-orange-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/circle-purple-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/circle-red-blue-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/circle-red-cyan-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/circle-red-green-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/circle-red-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/circle-redpurple-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/circle-white-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/circle-yellow-blue-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/circle-yellow-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/color-circles.svg"
    "/home/oelyaz/Work/ART/data/images/svg/color-picker-add-hicontrast.svg"
    "/home/oelyaz/Work/ART/data/images/svg/color-picker-add.svg"
    "/home/oelyaz/Work/ART/data/images/svg/color-picker-bars.svg"
    "/home/oelyaz/Work/ART/data/images/svg/color-picker-hicontrast.svg"
    "/home/oelyaz/Work/ART/data/images/svg/color-picker-hide.svg"
    "/home/oelyaz/Work/ART/data/images/svg/color-picker-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/color-picker.svg"
    "/home/oelyaz/Work/ART/data/images/svg/contrastmask-off.svg"
    "/home/oelyaz/Work/ART/data/images/svg/contrastmask-on.svg"
    "/home/oelyaz/Work/ART/data/images/svg/copy-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/copy.svg"
    "/home/oelyaz/Work/ART/data/images/svg/crop-auto-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/crop-auto.svg"
    "/home/oelyaz/Work/ART/data/images/svg/crop-point-hicontrast.svg"
    "/home/oelyaz/Work/ART/data/images/svg/crop-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/crop.svg"
    "/home/oelyaz/Work/ART/data/images/svg/crossed-arrows-in.svg"
    "/home/oelyaz/Work/ART/data/images/svg/crossed-arrows-out.svg"
    "/home/oelyaz/Work/ART/data/images/svg/crosshair-adjust.svg"
    "/home/oelyaz/Work/ART/data/images/svg/crosshair-hicontrast.svg"
    "/home/oelyaz/Work/ART/data/images/svg/crosshair-node-curve.svg"
    "/home/oelyaz/Work/ART/data/images/svg/crosshair-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/curve-catmullrom-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/curve-catmullrom.svg"
    "/home/oelyaz/Work/ART/data/images/svg/curve-controlpoints-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/curve-controlpoints.svg"
    "/home/oelyaz/Work/ART/data/images/svg/curve-flat-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/curve-flat.svg"
    "/home/oelyaz/Work/ART/data/images/svg/curve-linear-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/curve-linear.svg"
    "/home/oelyaz/Work/ART/data/images/svg/curve-nurbs-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/curve-nurbs.svg"
    "/home/oelyaz/Work/ART/data/images/svg/curve-parametric-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/curve-parametric.svg"
    "/home/oelyaz/Work/ART/data/images/svg/curve-spline-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/curve-spline.svg"
    "/home/oelyaz/Work/ART/data/images/svg/detail.svg"
    "/home/oelyaz/Work/ART/data/images/svg/device-floppy.svg"
    "/home/oelyaz/Work/ART/data/images/svg/device-hdd.svg"
    "/home/oelyaz/Work/ART/data/images/svg/device-network.svg"
    "/home/oelyaz/Work/ART/data/images/svg/device-optical.svg"
    "/home/oelyaz/Work/ART/data/images/svg/device-usb.svg"
    "/home/oelyaz/Work/ART/data/images/svg/distortion-auto-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/distortion-auto.svg"
    "/home/oelyaz/Work/ART/data/images/svg/distortion-barrel-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/distortion-barrel.svg"
    "/home/oelyaz/Work/ART/data/images/svg/distortion-pincushion-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/distortion-pincushion.svg"
    "/home/oelyaz/Work/ART/data/images/svg/drawn-mask-add-bounded.svg"
    "/home/oelyaz/Work/ART/data/images/svg/edit-point.svg"
    "/home/oelyaz/Work/ART/data/images/svg/edit-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/edit.svg"
    "/home/oelyaz/Work/ART/data/images/svg/empty.svg"
    "/home/oelyaz/Work/ART/data/images/svg/env-bright.svg"
    "/home/oelyaz/Work/ART/data/images/svg/env-dark.svg"
    "/home/oelyaz/Work/ART/data/images/svg/env-dim.svg"
    "/home/oelyaz/Work/ART/data/images/svg/env-verybright.svg"
    "/home/oelyaz/Work/ART/data/images/svg/equilizer-narrow.svg"
    "/home/oelyaz/Work/ART/data/images/svg/equilizer-wide.svg"
    "/home/oelyaz/Work/ART/data/images/svg/expander-closed-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/expander-open-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/exposure.svg"
    "/home/oelyaz/Work/ART/data/images/svg/false-colors-off.svg"
    "/home/oelyaz/Work/ART/data/images/svg/false-colors.svg"
    "/home/oelyaz/Work/ART/data/images/svg/fast-export-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/filetype-hdr.svg"
    "/home/oelyaz/Work/ART/data/images/svg/filetype-ps.svg"
    "/home/oelyaz/Work/ART/data/images/svg/filter-clear.svg"
    "/home/oelyaz/Work/ART/data/images/svg/filter-original.svg"
    "/home/oelyaz/Work/ART/data/images/svg/filter-original2.svg"
    "/home/oelyaz/Work/ART/data/images/svg/filter.svg"
    "/home/oelyaz/Work/ART/data/images/svg/flip-horizontal.svg"
    "/home/oelyaz/Work/ART/data/images/svg/flip-vertical.svg"
    "/home/oelyaz/Work/ART/data/images/svg/focusscreen-off.svg"
    "/home/oelyaz/Work/ART/data/images/svg/focusscreen-on.svg"
    "/home/oelyaz/Work/ART/data/images/svg/folder-closed-desktop-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/folder-closed-desktop.svg"
    "/home/oelyaz/Work/ART/data/images/svg/folder-closed-home-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/folder-closed-home.svg"
    "/home/oelyaz/Work/ART/data/images/svg/folder-closed-recent-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/folder-closed-recent.svg"
    "/home/oelyaz/Work/ART/data/images/svg/folder-closed-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/folder-closed.svg"
    "/home/oelyaz/Work/ART/data/images/svg/folder-open-recent-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/folder-open-recent.svg"
    "/home/oelyaz/Work/ART/data/images/svg/folder-open-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/folder-open.svg"
    "/home/oelyaz/Work/ART/data/images/svg/folder-recurse-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/fullscreen-enter.svg"
    "/home/oelyaz/Work/ART/data/images/svg/fullscreen-leave.svg"
    "/home/oelyaz/Work/ART/data/images/svg/gamut-hist.svg"
    "/home/oelyaz/Work/ART/data/images/svg/gamut-plus.svg"
    "/home/oelyaz/Work/ART/data/images/svg/gamut-softproof.svg"
    "/home/oelyaz/Work/ART/data/images/svg/gamut-warning-monitor.svg"
    "/home/oelyaz/Work/ART/data/images/svg/gamut-warning.svg"
    "/home/oelyaz/Work/ART/data/images/svg/gamut_srgb_prophoto_xy.svg"
    "/home/oelyaz/Work/ART/data/images/svg/gears-pause.svg"
    "/home/oelyaz/Work/ART/data/images/svg/gears-play.svg"
    "/home/oelyaz/Work/ART/data/images/svg/gears-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/gears.svg"
    "/home/oelyaz/Work/ART/data/images/svg/goto-end-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/goto-start-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/grid.svg"
    "/home/oelyaz/Work/ART/data/images/svg/hand-closed-hicontrast.svg"
    "/home/oelyaz/Work/ART/data/images/svg/hand-open-hicontrast.svg"
    "/home/oelyaz/Work/ART/data/images/svg/hand-open.svg"
    "/home/oelyaz/Work/ART/data/images/svg/hidpi.svg"
    "/home/oelyaz/Work/ART/data/images/svg/histogram-bar-off-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/histogram-bar-on-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/histogram-bayer-off-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/histogram-bayer-on-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/histogram-blue-off-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/histogram-blue-on-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/histogram-ellipsis-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/histogram-gold-off-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/histogram-gold-on-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/histogram-green-off-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/histogram-green-on-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/histogram-mode-linear-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/histogram-mode-logx-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/histogram-mode-logxy-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/histogram-red-off-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/histogram-red-on-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/histogram-silver-off-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/histogram-silver-on-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/histogram-type-histogram-raw-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/histogram-type-histogram-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/histogram-type-parade-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/histogram-type-vectorscope-hc-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/histogram-type-vectorscope-hs-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/histogram-type-waveform-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/histogram.svg"
    "/home/oelyaz/Work/ART/data/images/svg/hourglass.svg"
    "/home/oelyaz/Work/ART/data/images/svg/info-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/info.svg"
    "/home/oelyaz/Work/ART/data/images/svg/intent-absolute.svg"
    "/home/oelyaz/Work/ART/data/images/svg/intent-perceptual.svg"
    "/home/oelyaz/Work/ART/data/images/svg/intent-relative.svg"
    "/home/oelyaz/Work/ART/data/images/svg/intent-saturation.svg"
    "/home/oelyaz/Work/ART/data/images/svg/light_pipeline_off.svg"
    "/home/oelyaz/Work/ART/data/images/svg/light_pipeline_on.svg"
    "/home/oelyaz/Work/ART/data/images/svg/local-edit.svg"
    "/home/oelyaz/Work/ART/data/images/svg/magnifier-1to1-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/magnifier-1to1.svg"
    "/home/oelyaz/Work/ART/data/images/svg/magnifier-crop.svg"
    "/home/oelyaz/Work/ART/data/images/svg/magnifier-fit.svg"
    "/home/oelyaz/Work/ART/data/images/svg/magnifier-minus-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/magnifier-minus.svg"
    "/home/oelyaz/Work/ART/data/images/svg/magnifier-plus-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/magnifier-plus.svg"
    "/home/oelyaz/Work/ART/data/images/svg/magnifier.svg"
    "/home/oelyaz/Work/ART/data/images/svg/metadata.svg"
    "/home/oelyaz/Work/ART/data/images/svg/node-move-nw-se-hicontrast.svg"
    "/home/oelyaz/Work/ART/data/images/svg/node-move-sw-ne-hicontrast.svg"
    "/home/oelyaz/Work/ART/data/images/svg/node-move-x-hicontrast.svg"
    "/home/oelyaz/Work/ART/data/images/svg/node-move-xy-hicontrast.svg"
    "/home/oelyaz/Work/ART/data/images/svg/node-move-y-hicontrast.svg"
    "/home/oelyaz/Work/ART/data/images/svg/one-to-one-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/ornament1.svg"
    "/home/oelyaz/Work/ART/data/images/svg/padlock-locked-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/padlock-unlocked-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/palette-brush.svg"
    "/home/oelyaz/Work/ART/data/images/svg/panel-to-bottom.svg"
    "/home/oelyaz/Work/ART/data/images/svg/panel-to-left.svg"
    "/home/oelyaz/Work/ART/data/images/svg/panel-to-right.svg"
    "/home/oelyaz/Work/ART/data/images/svg/panel-to-top.svg"
    "/home/oelyaz/Work/ART/data/images/svg/paste.svg"
    "/home/oelyaz/Work/ART/data/images/svg/pen-ocra-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/perspective-aspect-horizontal-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/perspective-aspect-vertical-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/perspective-horizontal-left-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/perspective-horizontal-left.svg"
    "/home/oelyaz/Work/ART/data/images/svg/perspective-horizontal-right-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/perspective-horizontal-right.svg"
    "/home/oelyaz/Work/ART/data/images/svg/perspective-horizontal-vertical.svg"
    "/home/oelyaz/Work/ART/data/images/svg/perspective-shear-left-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/perspective-shear-right-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/perspective-vertical-bottom-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/perspective-vertical-bottom.svg"
    "/home/oelyaz/Work/ART/data/images/svg/perspective-vertical-top-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/perspective-vertical-top.svg"
    "/home/oelyaz/Work/ART/data/images/svg/power-inconsistent-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/power-off-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/power-on-small-faded.svg"
    "/home/oelyaz/Work/ART/data/images/svg/power-on-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/preferences.svg"
    "/home/oelyaz/Work/ART/data/images/svg/profile-append.svg"
    "/home/oelyaz/Work/ART/data/images/svg/profile-filled.svg"
    "/home/oelyaz/Work/ART/data/images/svg/profile-partial.svg"
    "/home/oelyaz/Work/ART/data/images/svg/raw-clip-curve.svg"
    "/home/oelyaz/Work/ART/data/images/svg/raw-film-curve.svg"
    "/home/oelyaz/Work/ART/data/images/svg/raw-linear-curve.svg"
    "/home/oelyaz/Work/ART/data/images/svg/raw-shadow-curve.svg"
    "/home/oelyaz/Work/ART/data/images/svg/redo-all.svg"
    "/home/oelyaz/Work/ART/data/images/svg/redo-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/redo.svg"
    "/home/oelyaz/Work/ART/data/images/svg/refresh-red-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/refresh-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/refresh.svg"
    "/home/oelyaz/Work/ART/data/images/svg/remove-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/remove.svg"
    "/home/oelyaz/Work/ART/data/images/svg/rotate-aroundnode-hicontrast.svg"
    "/home/oelyaz/Work/ART/data/images/svg/rotate-aroundnode.svg"
    "/home/oelyaz/Work/ART/data/images/svg/rotate-left-90.svg"
    "/home/oelyaz/Work/ART/data/images/svg/rotate-left-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/rotate-left.svg"
    "/home/oelyaz/Work/ART/data/images/svg/rotate-right-90.svg"
    "/home/oelyaz/Work/ART/data/images/svg/rotate-right-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/rotate-right.svg"
    "/home/oelyaz/Work/ART/data/images/svg/rotate-straighten-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/rotate-straighten.svg"
    "/home/oelyaz/Work/ART/data/images/svg/rt-logo.svg"
    "/home/oelyaz/Work/ART/data/images/svg/save-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/save.svg"
    "/home/oelyaz/Work/ART/data/images/svg/saved-no-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/saved-yes-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/splash.svg"
    "/home/oelyaz/Work/ART/data/images/svg/spot-active-target.svg"
    "/home/oelyaz/Work/ART/data/images/svg/spot-active.svg"
    "/home/oelyaz/Work/ART/data/images/svg/spot-normal-target.svg"
    "/home/oelyaz/Work/ART/data/images/svg/spot-normal.svg"
    "/home/oelyaz/Work/ART/data/images/svg/spot-prelight-target.svg"
    "/home/oelyaz/Work/ART/data/images/svg/spot-prelight.svg"
    "/home/oelyaz/Work/ART/data/images/svg/square-toggle-black-off-narrow.svg"
    "/home/oelyaz/Work/ART/data/images/svg/square-toggle-black-on-narrow.svg"
    "/home/oelyaz/Work/ART/data/images/svg/square-toggle-blue-off-narrow.svg"
    "/home/oelyaz/Work/ART/data/images/svg/square-toggle-blue-on-narrow.svg"
    "/home/oelyaz/Work/ART/data/images/svg/square-toggle-gray-off-narrow.svg"
    "/home/oelyaz/Work/ART/data/images/svg/square-toggle-gray-on-narrow.svg"
    "/home/oelyaz/Work/ART/data/images/svg/square-toggle-green-off-narrow.svg"
    "/home/oelyaz/Work/ART/data/images/svg/square-toggle-green-on-narrow.svg"
    "/home/oelyaz/Work/ART/data/images/svg/square-toggle-luminosity-off-narrow.svg"
    "/home/oelyaz/Work/ART/data/images/svg/square-toggle-luminosity-on-narrow.svg"
    "/home/oelyaz/Work/ART/data/images/svg/square-toggle-red-off-narrow.svg"
    "/home/oelyaz/Work/ART/data/images/svg/square-toggle-red-on-narrow.svg"
    "/home/oelyaz/Work/ART/data/images/svg/square-toggle-theme-off-narrow.svg"
    "/home/oelyaz/Work/ART/data/images/svg/square-toggle-theme-on-narrow.svg"
    "/home/oelyaz/Work/ART/data/images/svg/square-toggle-white-off-narrow.svg"
    "/home/oelyaz/Work/ART/data/images/svg/square-toggle-white-on-narrow.svg"
    "/home/oelyaz/Work/ART/data/images/svg/star-gold-hollow-narrow.svg"
    "/home/oelyaz/Work/ART/data/images/svg/star-gold-hollow-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/star-gold-narrow.svg"
    "/home/oelyaz/Work/ART/data/images/svg/star-gold-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/star-hollow-narrow.svg"
    "/home/oelyaz/Work/ART/data/images/svg/star-hollow-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/star-narrow.svg"
    "/home/oelyaz/Work/ART/data/images/svg/star-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/star.svg"
    "/home/oelyaz/Work/ART/data/images/svg/template-16.svg"
    "/home/oelyaz/Work/ART/data/images/svg/template-24.svg"
    "/home/oelyaz/Work/ART/data/images/svg/template-narrow.svg"
    "/home/oelyaz/Work/ART/data/images/svg/tick-green-hollow-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/tick-green-hollow.svg"
    "/home/oelyaz/Work/ART/data/images/svg/tick-green-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/tick-green.svg"
    "/home/oelyaz/Work/ART/data/images/svg/tick-hollow-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/tick-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/tick.svg"
    "/home/oelyaz/Work/ART/data/images/svg/transform.svg"
    "/home/oelyaz/Work/ART/data/images/svg/trash-delete.svg"
    "/home/oelyaz/Work/ART/data/images/svg/trash-empty-show.svg"
    "/home/oelyaz/Work/ART/data/images/svg/trash-empty.svg"
    "/home/oelyaz/Work/ART/data/images/svg/trash-full-show.svg"
    "/home/oelyaz/Work/ART/data/images/svg/trash-full.svg"
    "/home/oelyaz/Work/ART/data/images/svg/trash-hide-deleted.svg"
    "/home/oelyaz/Work/ART/data/images/svg/trash-remove-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/trash-remove.svg"
    "/home/oelyaz/Work/ART/data/images/svg/trash-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/undo-all.svg"
    "/home/oelyaz/Work/ART/data/images/svg/undo-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/undo.svg"
    "/home/oelyaz/Work/ART/data/images/svg/volume-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/wand.svg"
    "/home/oelyaz/Work/ART/data/images/svg/warning-highlights.svg"
    "/home/oelyaz/Work/ART/data/images/svg/warning-shadows.svg"
    "/home/oelyaz/Work/ART/data/images/svg/warning-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/warning.svg"
    "/home/oelyaz/Work/ART/data/images/svg/wavelets.svg"
    "/home/oelyaz/Work/ART/data/images/svg/wb-auto-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/wb-auto.svg"
    "/home/oelyaz/Work/ART/data/images/svg/wb-camera-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/wb-camera.svg"
    "/home/oelyaz/Work/ART/data/images/svg/wb-cloudy-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/wb-cloudy.svg"
    "/home/oelyaz/Work/ART/data/images/svg/wb-custom-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/wb-custom.svg"
    "/home/oelyaz/Work/ART/data/images/svg/wb-custom2-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/wb-flash-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/wb-flash.svg"
    "/home/oelyaz/Work/ART/data/images/svg/wb-fluorescent-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/wb-fluorescent.svg"
    "/home/oelyaz/Work/ART/data/images/svg/wb-lamp-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/wb-lamp.svg"
    "/home/oelyaz/Work/ART/data/images/svg/wb-led-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/wb-led.svg"
    "/home/oelyaz/Work/ART/data/images/svg/wb-shade-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/wb-shade.svg"
    "/home/oelyaz/Work/ART/data/images/svg/wb-sun-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/wb-sun.svg"
    "/home/oelyaz/Work/ART/data/images/svg/wb-tungsten-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/wb-tungsten.svg"
    "/home/oelyaz/Work/ART/data/images/svg/wb-water-small.svg"
    "/home/oelyaz/Work/ART/data/images/svg/wb-water.svg"
    "/home/oelyaz/Work/ART/data/images/svg/window-add.svg"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/./images" TYPE FILE FILES
    "/home/oelyaz/Work/ART/data/images/png/ART-logo-1024.png"
    "/home/oelyaz/Work/ART/data/images/png/ART-logo-128.png"
    "/home/oelyaz/Work/ART/data/images/png/ART-logo-16.png"
    "/home/oelyaz/Work/ART/data/images/png/ART-logo-24.png"
    "/home/oelyaz/Work/ART/data/images/png/ART-logo-256.png"
    "/home/oelyaz/Work/ART/data/images/png/ART-logo-32.png"
    "/home/oelyaz/Work/ART/data/images/png/ART-logo-48.png"
    "/home/oelyaz/Work/ART/data/images/png/ART-logo-512.png"
    "/home/oelyaz/Work/ART/data/images/png/ART-logo-64.png"
    "/home/oelyaz/Work/ART/data/images/png/empty.png"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/./images" TYPE FILE FILES
    "/home/oelyaz/Work/ART/data/images/ART-logo.svg"
    "/home/oelyaz/Work/ART/data/images/ART.ico"
    "/home/oelyaz/Work/ART/data/images/Spinning_top.svg"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/./images" TYPE DIRECTORY FILES "/home/oelyaz/Work/ART/data/images/icons")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "libart_data" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/." TYPE DIRECTORY FILES "/home/oelyaz/Work/ART/data/ctlscripts" FILES_MATCHING REGEX "/[^/]*\\.ctl$")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "libart_data" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/." TYPE DIRECTORY FILES "/home/oelyaz/Work/ART/data/luts" FILES_MATCHING REGEX ".*[^~]$")
endif()

string(REPLACE ";" "\n" CMAKE_INSTALL_MANIFEST_CONTENT
       "${CMAKE_INSTALL_MANIFEST_FILES}")
if(CMAKE_INSTALL_LOCAL_ONLY)
  file(WRITE "/home/oelyaz/Work/ART/build-cli/data/install_local_manifest.txt"
     "${CMAKE_INSTALL_MANIFEST_CONTENT}")
endif()
