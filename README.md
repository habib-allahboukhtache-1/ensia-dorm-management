# ENSIA Dormitory & Restaurant Management System

![C++](https://img.shields.io/badge/C++-17-blue.svg)
![Qt](https://img.shields.io/badge/Qt-6.x-green.svg)
![Architecture](https://img.shields.io/badge/Architecture-4--Tier-orange.svg)

A robust, enterprise-grade desktop application built in C++ to manage dormitory room allocations, student profiles, and university restaurant menus. Designed with a strict separation of concerns, the system features a custom Qt-based GUI, an independent data persistence layer, and a highly modular domain model.

## 🌟 Key Features

* **Dual-Role Access Control**: 
  * **Administrator Portal**: Manage students, allocate dormitory rooms, create restaurant menus, and view live statistical dashboards.
  * **Student Portal**: View personal profiles, check assigned room/roommate details, and browse the weekly restaurant menu.
* **Live Statistical Dashboard**: Real-time tracking of total students, room occupancy rates, and active menus with dynamic UI updates.
* **Resilient Data Persistence**: Custom JSON serialization layer with built-in data corruption detection and automatic `.bak` recovery fallbacks.
* **Modern Dark UI**: A responsive, custom-styled graphical user interface built entirely with Qt and QSS, featuring hover animations, interactive tables, and toast notifications.
* **Memory Safety**: Strict use of ID-based referencing between layers (eliminating dangling pointers) and modern smart pointers (`std::unique_ptr`) for session management.

## 🏗️ Architecture

The project strictly adheres to a **4-Layer Architecture** to ensure maintainability and testability:

1. **Domain Layer**: The core business entities (`Student`, `Dormitory`, `Room`, `Menu`, `User`). Contains zero dependencies on UI or databases.
2. **Application Layer**: Business logic orchestrators (`StudentService`, `AllocationService`, `StatisticsManager`). 
3. **Infrastructure Layer**: Handles JSON file I/O, serialization, data parsing, and fallback safety mechanisms. Implements Repository interfaces used by the Application layer.
4. **Presentation Layer**: Qt-based UI components, dialogs, and windows (`MainWindow`, `DashboardWindow`, `StatCard`). 

## 🛠️ Built With

* **Language**: Standard C++17
* **Framework**: Qt (Widgets & Core)
* **Build System**: CMake
* **Persistence**: Native JSON (via `QJsonDocument`)

## 🚀 Getting Started

### Prerequisites
* **CMake** (version 3.16 or higher)
* **Qt 6** (Core, Gui, Widgets modules)
* A modern C++ compiler (MSVC, GCC, or Clang)

### Compilation & Execution
```bash
# Clone the repository
git clone https://github.com/habib-allahboukhtache-1/ensia-dorm-management.git
cd ensia-dorm-management

# Generate build files
mkdir build
cd build
cmake ..

# Build the executable
cmake --build .

# Run the application
./DormRestaurantManagementSystem
```

## 🔒 Security & Reliability

* **Graceful Error Handling**: Implements a custom `Result<T>` wrapper to safely pass success/failure states and error messages across layers without relying on heavy try/catch blocks.
* **Data Integrity**: Never overwrites existing JSON databases without first verifying that the new data stream is valid and properly formatted.

---
*Developed as a capstone Object-Oriented Programming (OOP) project at ENSIA.*
