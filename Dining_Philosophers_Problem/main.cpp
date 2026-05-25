#include <iostream>
#include <thread>
#include <vector>
#include <chrono>
#include <string>
#include <algorithm>
#include <random>

#include <semaphore>
#include <atomic>
#include <mutex>

using namespace std;

const int phil_numb = 5;
mutex forks[phil_numb];
mutex mtx_print;

enum Condition {THINK, HUNGRY, EAT, STUCK, WAIT_FOR_SECOND};
atomic<Condition> conditions[phil_numb];
atomic<int> fork_owner[phil_numb];
atomic<bool> works(true);

counting_semaphore<phil_numb-1> waiter(phil_numb-1);

void random_waiting(int min_ms, int max_ms)
{
    static thread_local mt19937 generator(random_device{}());
    uniform_int_distribution<int> distribution(min_ms, max_ms);
    this_thread::sleep_for(chrono::milliseconds(distribution(generator)));
}

string draw_fork(int id_fork)
{
    int owner = fork_owner[id_fork].load();
    if (owner == -1)
    {
        return "\033[32m -- \033[0m";
    } else
    {
        return "\033[31m[" + to_string(owner) + "]\033[0m";
    }
}

void draw_table()
{

    auto start_time = chrono::steady_clock::now();

    while (works)
    {
        cout << "\033[2J\033[1;1H";

        lock_guard<mutex> lock(mtx_print);
        auto now = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(now - start_time).count();

        cout << "=== PROBLEM UCZTUJACYCH FILOZOFOW ===\n";
        cout << "Czas symulacji: " << elapsed << "s\n";
        cout << "Legenda: [M]ysli, [G]lodny, [J]e, [C1] - ma 1 widelec\n";
        cout << "Widelce: -- (wolny), [X] (trzyma go filozof X)\n\n";

        auto get_symbol = [](int id) {
            switch(conditions[id].load()) {
            case THINK: return "\033[90m(  M  )\033[0m"; // Szary
            case HUNGRY: return "\033[33m(GLOD )\033[0m"; // Żółty
            case WAIT_FOR_SECOND: return "\033[35m(MA 1 )\033[0m"; // Magenta (krytyczny moment)
            case EAT: return "\033[31m( JEM )\033[0m";    // Czerwony
            default: return "( ? )";
            }
        };
        std::cout << "          " << get_symbol(0) << "\n";
        std::cout << "      " << draw_fork(0) << "         " << draw_fork(1) << "\n\n";

        std::cout << " " << get_symbol(4) << "           " << get_symbol(1) << "\n";
        std::cout << "   " << draw_fork(4) << "                 " << draw_fork(2) << "\n\n";

        std::cout << "    " << get_symbol(3) << "     " << get_symbol(2) << "\n";
        std::cout << "           " << draw_fork(3) << "\n";

        // Wykrywanie wizualne zakleszczenia dla uzytkownika
        bool deadlock_detected = true;
        for(int i=0; i<phil_numb; i++) {
            if (conditions[i] != WAIT_FOR_SECOND) deadlock_detected = false;
        }
        if (deadlock_detected) {
            std::cout << "\n\033[41;37m!!! ZAKLESZCZENIE (DEADLOCK) !!!\033[0m\n";
            std::cout << "Kazdy trzyma lewy widelec i czeka na prawy.\n";
            std::cout << "System stanal.\n";
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100));

    }
}

void philosopher(int id, int mode)
{
    int left = id;
    int right = (id+1)%phil_numb;

    static std::once_flag flag;
    std::call_once(flag, [](){
        for(int i=0; i<phil_numb; i++) fork_owner[i] = -1;
    });
    while (works)
    {
        // myslenie
        conditions[id] = THINK;
        random_waiting(100,500);

        // glodny
        conditions[id] = HUNGRY;
        random_waiting(10, 100);

        if (mode==1)
        {
            forks[left].lock();
            fork_owner[left] = id;
            conditions[id] = WAIT_FOR_SECOND;
            random_waiting(500, 1500);
            forks[right].lock();
            fork_owner[right] = id;
        } else if (mode==2)
        {
            waiter.acquire();
            forks[left].lock();
            fork_owner[left] = id;
            conditions[id] = WAIT_FOR_SECOND;
            forks[right].lock();
            fork_owner[right] = id;
        } else if (mode==3)
        {
            int first = min(right, left);
            int second = max(right, left);
            forks[first].lock();
            fork_owner[first] = id;
            conditions[id] = WAIT_FOR_SECOND;
            forks[second].lock();
            fork_owner[second] = id;
        }

        conditions[id] = EAT;
        random_waiting(1000, 2500);

        fork_owner[left] = -1;
        fork_owner[right] = -1;

        forks[left].unlock();
        forks[right].unlock();

        if (mode == 2)
        {
            waiter.release();
        }
    }
}


int main()
{
    int choice;
    std::cout << "Wybierz algorytm:\n";
    std::cout << "1. Rozwiazanie naiwne (Mozliwe zakleszczenie)\n";
    std::cout << "2. Rozwiazanie z Kelnerem\n";
    std::cout << "3. Hierarchia zasobow\n";
    std::cout << "Twoj wybor: ";
    std::cin >> choice;

    thread thread_ui(draw_table);
    vector<thread> threads;
    for (int i = 0; i < phil_numb; i++)
    {
        threads.emplace_back(philosopher, i, choice);
    }

    this_thread::sleep_for(chrono::seconds(30));

    works = false;
    thread_ui.join();
    for (auto& t: threads)
    {
        t.detach();
    }

    cout << "\nKoniec symulacji!\n";
    return 0;
}