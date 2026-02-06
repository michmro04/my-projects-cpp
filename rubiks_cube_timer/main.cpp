// ===== GENERATOR SCRAMBLI I TIMER DO KOSTKI RUBIKA 3x3 ===== //

#include <iostream>
#include <conio.h>
#include <windows.h>
#include <thread>
#include <chrono>

#define LETTERS 20
#define DOUBLE 5
#define PRIM 5
using namespace std;

// Definicja wêz³a listy jednokierunkowej
struct Node {
    double data;
    Node* prev;
};

// Klasa dla stosu
class Stack {
private:
    Node* top;

public:
    Stack() {
        top = nullptr;
    }

    bool isEmpty() {
        return top == nullptr;
    }

    void push(double value) {
        Node* newNode = new Node;
        newNode->data = value;
        newNode->prev = top;
        top = newNode;
    }

    void pop() {
        if (!isEmpty()) {
            Node* temp = top;
            top = top->prev;
            delete temp;
        }
        else {
            cout << "Stack is empty" << endl;
        }
    }

    int peak() {
        if (!isEmpty()) {
            return top->data;
        }
        else {
            cout << "Stack is empty" << endl;
        }
    }

    void display() {
        if (!isEmpty()) {
            Node* curr = top;
            while (curr != nullptr) {
                cout << curr->data << ", ";
                curr = curr->prev;
            }
        }
        else {
            cout << "Stack is empty" << endl;
        }
    }

    int size() {
        if (!isEmpty()) {
            int size = 0;
            Node* curr = top;
            while (curr != nullptr) {
                size++;
                curr = curr->prev;
            }
            return size;
        }
        else {
            cout << "Stack is empty" << endl;
        }
    }

    void average(int quantity) {
        int size = Stack::size();

        if (size >= quantity) {
            double sum = 0;
            Node* curr = top;

            for (int i = 0; i < quantity; i++) {
                sum += curr->data;
                curr = curr->prev;
            }
            double result = sum / quantity;
            cout << "Avg" << quantity << ".: " << result << "s." << endl;
        }
        else {
            cout << "Avg" << quantity << ".: . . ." << endl;
        }
    }

    double best() {
        if (isEmpty()) {
            cout << "Stack is empty." << endl;
            return -1;
        }
        else {
            double best = top->data;
            Node* curr = top;
            while (curr != nullptr) {
                if (curr->data < best) {
                    best = curr->data;
                }
                curr = curr->prev;
            }
            return best;
        }
    }

    double worst() {
        if (isEmpty()) {
            cout << "Stack is empty." << endl;
            return -1;
        }
        else {
            double worst = top->data;
            Node* curr = top;
            while (curr != nullptr) {
                if (curr->data > worst) {
                    worst = curr->data;
                }
                curr = curr->prev;
            }
            return worst;
        }
    }

    ~Stack() {
        while (top != nullptr) {
            pop();
        }
    }
};

LARGE_INTEGER getFrequency() {
    LARGE_INTEGER frequency;
    QueryPerformanceFrequency(&frequency);
    return frequency;
}

LARGE_INTEGER getCounter() {
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    return counter;
}

double calculateElapsedTimeInMilliseconds(LARGE_INTEGER start, LARGE_INTEGER end, LARGE_INTEGER frequency) {
    double elapsedTime = double(end.QuadPart - start.QuadPart) * 1000.0 / double(frequency.QuadPart);
    return round(elapsedTime);
}

int main() {
    cout << " ========================= RUBIK'S CUBE TIMER =========================" << endl;
    cout << endl;

    // === SCRAMBLE === //
    const char* moves[6] = { "U", "D", "R", "L", "F", "B" }; //tablica z mo¿liwymi ruchami na kostce

    srand(time(NULL));

    int prev_move = -1;
    int round = 0;
    Stack stack;

    LARGE_INTEGER frequency = getFrequency();


    while (true) {
        cout << ++round << ". SCRAMBLE: " << " - - - - - " << endl;

        for (int i = 0; i < LETTERS; i++) {
            int curr_move;

            //unikamy przypadku, gdzie poprzedni i aktualny ruch jest na tej samej œcianie np U i U''
            do {
                 curr_move = rand() % 6;
            } while (curr_move == prev_move);

            prev_move = curr_move;

            cout << moves[curr_move]; //wypisujemy ruch

            if ((rand() % DOUBLE == 0)) //prawdopodobieñstwo na 2 to 20%
                cout << '2';
            if ((rand() % PRIM == 0)) //prawdopodobieñstwo na ' to 20%
                cout << "'";

            if (i < LETTERS - 1) { //wstawianie ,
                cout << ", ";
            }
        }
        cout << endl;

        // === TIMER === //

        cout << "Press SPACE to START PREINSPECTION." << endl;

        bool isRunning = false;
        bool isPreinspecting = false;
        bool startTimer = false;
        bool isCounting = false;
        LARGE_INTEGER startTime, endTime, startPre, endPre;
        double extraTime;
        char button1, button2;
        double preinspection;
        while (true) {
            // jeœli naciœniêto klawisz
            if (_kbhit()) {

                button1 = _getch(); // odczytanie naciœniêtego klawisza

                if (button1 == ' ') {
                    if (!isRunning && !isPreinspecting) {
                        isPreinspecting = true;
                        startPre = getCounter();
                        isCounting = true;

                        // Start nowego w¹tku do wyœwietlania czasu
                        thread preinspectTimer([&]() {
                            while (isCounting) {
                                LARGE_INTEGER currentTime = getCounter();
                                double elapsedPreTime = calculateElapsedTimeInMilliseconds(startPre, currentTime, frequency) / 1000.0;
                                preinspection = elapsedPreTime;

                                if (elapsedPreTime > 15 && elapsedPreTime < 17) {
                                    cout << "\rPreinspecting . . .  +2s ";
                                }
                                else if (elapsedPreTime >= 17) {
                                    cout << "\rPreinspecting . . . DNF ";
                                }
                                else {
                                    // Nadpisanie poprzedniego wyniku na ekranie, aby pokazywa³o aktualny czas preinspekcji
                                    cout << "\rPreinspecting . . . " << elapsedPreTime << "s ";
                                }
                                Sleep(10); 
                            }
                        });

                        preinspectTimer.detach();  // Uruchom w¹tek niezale¿nie, aby dzia³a³ w tle
                        cout << "Press SPACE to START TIMER." << endl;
                    }
                                            
                    else if (!isRunning && isPreinspecting) {                        
                        
                        isCounting = false;
                        
                        isPreinspecting = false;

                        cout << "Preinspection: " << preinspection << "s." << endl;
                        if (preinspection <= 15.0) {
                            extraTime = 0.0;
                            cout << "No penalty." << endl;
                        }
                        else if (preinspection > 15.0 && preinspection <= 17.0) {
                            extraTime = 2.0;
                            cout << "Penalty +2s." << endl;
                        }
                        else {
                            cout << "DNF" << endl;
                            isRunning = true;
                            break;
                        }
                    }                        

                    if (!isRunning && !isPreinspecting) {
                        startTime = getCounter();
                        isRunning = true;
                        startTimer = true;
                        cout << "Timer is running..." << endl;
                        cout << "Press SPACE to STOP TIMER." << endl;
                    }

                    else if (isRunning && startTimer) {
                        endTime = getCounter();
                        double result = calculateElapsedTimeInMilliseconds(startTime, endTime, frequency); // czas w milisekundach

                        isRunning = false;
                        cout << endl;

                        result = ((result / 1000.0)+extraTime);
                        cout << "Time: " << result << "s." << endl;
                        stack.push(result);
                        cout << "Best: " << stack.best() << "s." << endl;
                        cout << "Worst: " << stack.worst() << "s." << endl;
                        stack.average(round);
                        stack.average(5);
                        stack.average(12);
                        break;
                    }
                }
            }
            Sleep(100);
        }
        // === PYTANIE O KONTYNUACJÊ === //
        cout << endl;

        /*while (true)
        {
            cout << "Nastêpny scramble? (Y/N)" << endl;

            char odpowiedz;
            cin >> odpowiedz;
            if (odpowiedz == 'Y' || odpowiedz == 'y')
            {
                cout << "===== * * * * * ===== * * * * * =====" << endl;
                cout << endl;
                break;
            }
            else if (odpowiedz == 'N' || odpowiedz == 'n')
            {
                return 0;
            }
            else
            {
                cout << "Wybrano z³¹ opcjê :(" << endl;
            }
        }*/
    }

    return 0;
}