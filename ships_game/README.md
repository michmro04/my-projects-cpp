# 🚢 Console Battleship Game

A classic Battleship strategy game implementation in C++. The project demonstrates Object-Oriented Programming (OOP) principles, custom console rendering using UTF-8 characters, and basic AI logic.

## 🌟 Key Features
* **Object-Oriented Design**: Logic separated into `Board`, `Player`, and `Ship` classes.
* **Visuals**: Custom rendering engine using UTF-8 emojis for water, ships, and hits (🟦, 🚢, 💥).
* **Game Logic**:
    * Randomized ship placement algorithm with collision detection.
    * Turn-based gameplay vs Computer.
    * Input validation (coordinates parsing).
* **Cross-Platform Logic**: Core game logic is platform-agnostic (rendering uses Windows specific UTF-8 setup, easily adaptable).

## 🛠️ Tech Stack
* **Language**: C++ (ISO Standard)
* **Concepts**: OOP, Multidimensional Arrays, Randomization (srand), Input Stream Handling.
* **Environment**: Developed in Visual Studio / VS Code.

## 🚀 How to Run
1.  Navigate to the directory:
    ```bash
    cd ships_game
    ```
2.  Compile the source files:
    ```bash
    g++ main.cpp board.cpp ship.cpp player.cpp -o ships_game
    ```
3.  Run the executable:
    ```bash
    ./ships_game
    ```

## 📸 Preview
> The game utilizes the Windows Console API to render emojis correctly.