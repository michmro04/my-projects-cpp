# 🧩 Rubik's Cube Speedcubing Timer

A standalone, console-based timer for speedcubing enthusiasts, featuring a WCA-compliant scramble generator and a custom implementation of a Stack data structure.

**Note:** This project is implemented as a **single-file translation unit** for easy portability and quick compilation without complex build systems.

## 🚀 Key Technical Features
* **Custom Data Structures**: Implemented a raw pointer-based `Stack` (Last-In-First-Out) from scratch to handle solve history manually, demonstrating memory management fundamentals.
* **Windows API Integration**: Uses `QueryPerformanceCounter` and `QueryPerformanceFrequency` for high-precision microsecond timing, crucial for speedcubing.
* **Multithreading**: Utilizes `std::thread` to handle the "Inspection Time" countdown asynchronously, ensuring the UI remains responsive.
* **Algorithm**: Includes a scramble generator that prevents redundant moves (following basic WCA rules).

## 🛠️ Controls
* **SPACE**: 
    1. Start Inspection (15s countdown).
    2. Start Timer (Solve).
    3. Stop Timer.
* **ESC**: Exit the application.

## 📸 Usage
The application runs in the console. Ensure your terminal supports UTF-8 if you experience display issues, although the logic is encoding-agnostic.

## 💻 How to Compile & Run
Since it is a single file, you can compile it easily with g++:

```bash
g++ main.cpp -o timer
./timer