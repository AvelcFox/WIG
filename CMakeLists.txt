cmake_minimum_required(VERSION 3.20)

set(CMAKE_SYSTEM_NAME iOS)
set(CMAKE_OSX_DEPLOYMENT_TARGET 15.0)
set(CMAKE_OSX_ARCHITECTURES arm64)
set(CMAKE_OSX_SYSROOT /Applications/Xcode_16.4.app/Contents/Developer/Platforms/iPhoneOS.platform/Developer/SDKs/iPhoneOS.sdk)
set(CMAKE_SWIFT_COMPILER /Applications/Xcode_16.4.app/Contents/Developer/Toolchains/XcodeDefault.xctoolchain/usr/bin/swiftc)

project(WIGApp LANGUAGES CXX OBJCXX SWIFT)

# === Подпроекты ===
add_subdirectory(DX9Cube)
add_subdirectory(D3D9MetalTranslator)

# === Основной iOS таргет ===
file(GLOB_RECURSE WIGAPP_SOURCES
    "WIGApp/*.swift"
    "WIGApp/*.m"
    "WIGApp/*.mm"
    "WIGApp/*.h"
)

set(WIGAPP_RESOURCES
    WIGApp/Base.lproj/Main.storyboard
    WIGApp/Info.plist
)

add_executable(WIGApp MACOSX_BUNDLE ${WIGAPP_SOURCES} ${WIGAPP_RESOURCES})

# Подключаем библиотеки
target_link_libraries(WIGApp
    PRIVATE DX9Cube
    PRIVATE D3D9MetalTranslator
)

# Указываем, что это iOS проект и настраиваем его
set_target_properties(WIGApp PROPERTIES
    MACOSX_BUNDLE_INFO_PLIST ${CMAKE_CURRENT_SOURCE_DIR}/WIGApp/Info.plist
    XCODE_ATTRIBUTE_TARGETED_DEVICE_FAMILY "1,2"
    XCODE_ATTRIBUTE_DEVELOPMENT_TEAM "" # Можно оставить пустым
    XCODE_ATTRIBUTE_PRODUCT_BUNDLE_IDENTIFIER "com.example.WIGApp"
    XCODE_ATTRIBUTE_SWIFT_OBJC_BRIDGING_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/WIGApp/WIG-Bridging-Header.h"
)

# Добавляем фреймворки, необходимые для Metal и UIKit
target_link_libraries(WIGApp PRIVATE "-framework Foundation -framework Metal -framework MetalKit -framework UIKit")
