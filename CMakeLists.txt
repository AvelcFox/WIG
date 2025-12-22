cmake_minimum_required(VERSION 3.20)

project(WIGApp LANGUAGES C CXX OBJC OBJCXX)

# === Подпроекты ===
add_subdirectory(DX9Cube)
add_subdirectory(d3d9Metaltranslator)

# === Основной iOS таргет ===
file(GLOB_RECURSE WIGAPP_SOURCES
    "WIGApp/*.m"
    "WIGApp/*.mm"
    "WIGApp/*.h"
)

add_executable(WIGApp ${WIGAPP_SOURCES})

# Подключаем библиотеки
target_link_libraries(WIGApp
    PRIVATE DX9Cube
    PRIVATE d3d9Metaltranslator
)

# Указываем, что это iOS проект
set_target_properties(WIGApp PROPERTIES
    MACOSX_BUNDLE YES
    XCODE_ATTRIBUTE_TARGETED_DEVICE_FAMILY "1,2"
    XCODE_ATTRIBUTE_DEVELOPMENT_TEAM "YOUR_TEAM_ID" # Можно оставить пустым для сборки в Actions
)