cmake_minimum_required(VERSION 3.16)
project(InventorySystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Sql)

set(SRC_FILES
    src/main.cpp
    src/ui/MainWindow.cpp
    src/ui/Sidebar.cpp
    src/ui/components/DynamicFormGenerator.cpp
    src/ui/pages/AddProductPage.cpp
    src/ui/pages/ViewProductsPage.cpp
    src/ui/pages/NewOrderPage.cpp
    src/ui/pages/OrderHistoryPage.cpp
    src/ui/pages/AddCustomerPage.cpp
    src/ui/pages/CustomerListPage.cpp
    src/ui/pages/SalesReportPage.cpp
    src/ui/pages/InventoryHistoryPage.cpp
    src/services/ProductService.cpp
    src/data/DatabaseManager.cpp
)

add_executable(app ${SRC_FILES})

target_link_libraries(app Qt6::Widgets Qt6::Sql)