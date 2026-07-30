cmake_minimum_required(VERSION 3.20)
project(caffeineTui VERSION 0.0.1 LANGUAGES CXX)

set(FTXUI_DIR ${CMAKE_CURRENT_SOURCE_DIR}/third_party/ftxui)
if(CMAKE_SYSTEM_NAME STREQUAL "Linux" AND CMAKE_SYSTEM_PROCESSOR MATCHES "x86_64|amd64")
    set(FTXUI_PLATFORM "linux-x86_64")
elseif(CMAKE_SYSTEM_NAME STREQUAL "Darwin" AND CMAKE_SYSTEM_PROCESSOR MATCHES "arm64|aarch64")
    set(FTXUI_PLATFORM "darwin-arm64")
elseif(CMAKE_SYSTEM_NAME STREQUAL "Darwin" AND CMAKE_SYSTEM_PROCESSOR MATCHES "x86_64|amd64")
    set(FTXUI_PLATFORM "darwin-x86_64")
else()
    set(FTXUI_PLATFORM "${CMAKE_SYSTEM_NAME}-${CMAKE_SYSTEM_PROCESSOR}")
endif()

set(FTXUI_LIB_DIR ${FTXUI_DIR}/lib/${FTXUI_PLATFORM})
if(NOT EXISTS ${FTXUI_LIB_DIR}/libftxui-screen.a)
    message(FATAL_ERROR
            "Pre-built FTXUI libraries not found for ${FTXUI_PLATFORM}.\n"
            "Run: ./scripts/build-ftxui.sh\n"
            "Then re-run cmake.")
endif()

add_library(ftxui-screen STATIC IMPORTED)
set_target_properties(ftxui-screen PROPERTIES
        IMPORTED_LOCATION ${FTXUI_LIB_DIR}/libftxui-screen.a
        INTERFACE_INCLUDE_DIRECTORIES ${FTXUI_DIR}/include
)
add_library(ftxui-dom STATIC IMPORTED)
set_target_properties(ftxui-dom PROPERTIES
        IMPORTED_LOCATION ${FTXUI_LIB_DIR}/libftxui-dom.a
        INTERFACE_LINK_LIBRARIES ftxui-screen
)

add_library(ftxui-component STATIC IMPORTED)
set_target_properties(ftxui-component PROPERTIES
        IMPORTED_LOCATION ${FTXUI_LIB_DIR}/libftxui-component.a
        INTERFACE_LINK_LIBRARIES ftxui-dom
)

function(caffeineTui_configure target)
    target_compile_features(${target} PRIVATE cxx_std_20)
    set_target_properties(${target} PROPERTIES CXX_EXTENSIONS OFF POSITION_INDEPENDENT_CODE ON)
    target_compile_options(${target} PRIVATE
            $<$<CXX_COMPILER_ID:GNU,Clang,AppleClang>:-Wall -Wextra -Wpedantic>
            # Security hardening
            $<$<AND:$<CXX_COMPILER_ID:GNU,Clang,AppleClang>,$<NOT:$<CONFIG:Debug>>>:-fstack-protector-strong;-U_FORTIFY_SOURCE;-D_FORTIFY_SOURCE=2>
    )
endfunction()

add_executable(caffeineTui
    src/main.cpp src/App.cpp
        src/presentation/view/MainView.cpp
        src/presentation/view/MainView.h
        src/presentation/controller/IntakeController.cpp
        src/presentation/controller/IntakeController.h
        src/persistence/IntakeJsonMapper.cpp
        src/persistence/IntakeJsonMapper.h
        src/persistence/BeverageName.cpp
        src/persistence/BeverageName.h
        src/persistence/json/JsonIntakeRepository.cpp
        src/persistence/json/JsonIntakeRepository.h
        src/persistence/ConfigJsonMapper.cpp
        src/persistence/ConfigJsonMapper.h
        src/persistence/JsonConfigService.cpp
        src/persistence/JsonConfigService.h
        src/business/interfaces/IConfigService.h
        src/business/interfaces/IIntakeService.h
        src/business/interfaces/IntakeService.cpp
        src/business/interfaces/IntakeService.h
        src/business/repository/IIntakeRepository.h
        src/business/event/NotificationBus.h
        src/business/event/NotificationLevel.h
        src/business/model/CaffeineIntake.h
        src/business/model/BeverageCatalog.cpp
        src/business/model/BeverageCatalog.h
        src/business/model/DayBucketing.h
        src/business/model/CaffeineStatsCalculator.cpp
        src/business/model/CaffeineStatsCalculator.h
        src/business/dto/ChartData.h
        src/business/dto/IntakeRow.h
        src/business/dto/BeverageOption.h
        src/business/dto/IntakeRequest.h
        src/business/dto/DashboardSnapshot.h
        src/presentation/Palette.h
        src/presentation/view/Dashboard.cpp
        src/presentation/view/Dashboard.h
        src/presentation/view/CoffeeMug.cpp
        src/presentation/view/CoffeeMug.h
        src/presentation/view/UserInputs.cpp
        src/presentation/view/UserInputs.h
        src/presentation/view/Title.cpp
        src/presentation/view/Title.h
        src/presentation/view/ChartComponent.cpp
        src/presentation/view/ChartComponent.h
        src/business/model/CaffeineCalculator.cpp
        src/business/model/CaffeineCalculator.h
)

caffeineTui_configure(caffeineTui)
target_include_directories(caffeineTui PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
# JsonIntakeRepository's default path lives under the persistence layer's own
# source directory rather than depending on the process's working directory.
target_compile_definitions(caffeineTui PRIVATE
        CAFFEINETUI_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/src/persistence/json"
)
if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    target_link_options(caffeineTui PRIVATE -pie -Wl,-z,relro,-z,now)
endif()
target_link_libraries(caffeineTui PRIVATE
        ftxui-component
        ftxui-dom
        ftxui-screen
)

install(TARGETS caffeineTui RUNTIME DESTINATION bin)

