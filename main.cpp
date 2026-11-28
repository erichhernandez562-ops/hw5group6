#include <iostream>
#include <cstdlib>
#include <cassert>
#include <ctime>

using namespace std;

/*
Hey Eric, just make sure to include the prototypes for Bob_shoots, Aaron_shoots2, 
test_Bob_shoots, test_Aaron_shoots2, and run_strategy2_simulation at the top of this file.

Also make sure srand(time(0)); is called right at the beginning so the random simulations 
produce random results on the Jenkins server, don't want Charlie(The goat) winning every time.

Once everything else is done, ensure Strategy 2 yields a higher win percentage for Aaron than 
Strategy 1. When our parts are combined it should be fine.

Have a good one! Just add your stuff here.

*/

//Everything from this point until specified is Brooks' part of the assignment.

// Constants required by the rubric (Like total runs and accuracies.)
const int TOTAL_RUNS = 10000;
const int AARON_ACCURACY = 33; // 1/3 probability (~33%)
const int BOB_ACCURACY = 50;   // 1/2 probability (50%)
// Not including a var for Charlie since he is ELITE and never misses. The goat.

// ==========================================
// 3. Bob's Turn Implementation (Strategy 1)
// ==========================================
void Bob_shoots(bool& A_alive, bool& C_alive) {
    // Bob targets the most accurate shooter still alive.
    // Charlie is 100% accurate, Aaron is 33%. So Bob shoots at Charlie if alive.
    if (C_alive) {
        cout << "Bob is shooting at Charlie\n";
        int shoot_result = rand() % 100;
        if (shoot_result < BOB_ACCURACY) { // 50% chance to hit
            C_alive = false;
            cout << "Charlie is dead.\n";
        } else {
            cout << "Bob missed\n";
        }
    } else if (A_alive) {
        // If Charlie is dead, Bob targets Aaron
        cout << "Bob is shooting at Aaron\n";
        int shoot_result = rand() % 100;
        if (shoot_result < BOB_ACCURACY) {
            A_alive = false;
            cout << "Aaron is dead.\n";
        } else {
            cout << "Bob missed\n";
        }
    }
}

// ==========================================
// 5. Aaron's Turn Implementation (Strategy 2)
// ==========================================
void Aaron_shoots2(bool& B_alive, bool& C_alive) {
    // Strategy 2: Aaron intentionally misses his first shot when both opponents are alive.
    if (B_alive && C_alive) {
        cout << "Aaron intentionally misses his first shot\n";
        cout << "Both Bob and Charlie are alive.\n";
    } 
    else if (C_alive) {
        // If Bob is dead, Aaron shoots at Charlie (most accurate remaining)
        cout << "Aaron is shooting at Charlie\n";
        int shoot_result = rand() % 100;
        if (shoot_result < AARON_ACCURACY) {
            C_alive = false;
            cout << "Charlie is dead.\n";
        } else {
            cout << "Aaron misses.\n";
        }
    } 
    else if (B_alive) {
        // If Charlie is dead, Aaron shoots at Bob
        cout << "Aaron is shooting at Bob\n";
        int shoot_result = rand() % 100;
        if (shoot_result < AARON_ACCURACY) {
            B_alive = false;
            cout << "Bob is dead.\n";
        } else {
            cout << "Aaron misses.\n";
        }
    }
}

// ==========================================
// Unit Test Driver: Bob_shoots()
// ==========================================
void test_Bob_shoots(void) {
    cout << "Unit Testing 3: Function Bob_shoots (Aaron_alive, Charlie_alive)\n";
    
    // Case 1: Aaron alive, Charlie alive -> Bob shoots at Charlie
    bool a_alive = true, c_alive = true;
    Bob_shoots(a_alive, c_alive);
    
    // Case 2: Aaron dead, Charlie alive -> Bob shoots at Charlie
    a_alive = false; c_alive = true;
    Bob_shoots(a_alive, c_alive);
    
    // Case 3: Aaron alive, Charlie dead -> Bob shoots at Aaron
    a_alive = true; c_alive = false;
    Bob_shoots(a_alive, c_alive);
    
    cout << "Press any key to continue...\n\n";
}

// ==========================================
// Unit Test Driver: Aaron_shoots2()
// ==========================================
void test_Aaron_shoots2(void) {
    cout << "Unit Testing 5: Function Aaron_shoots2 (Bob_alive, Charlie_alive)\n";
    
    // Case 1: Bob alive, Charlie alive -> Aaron intentionally misses
    bool b_alive = true, c_alive = true;
    Aaron_shoots2(b_alive, c_alive);
    assert(b_alive == true && c_alive == true);
    
    // Case 2: Bob dead, Charlie alive -> Aaron shoots at Charlie
    b_alive = false; c_alive = true;
    Aaron_shoots2(b_alive, c_alive);
    
    // Case 3: Bob alive, Charlie dead -> Aaron shoots at Bob
    b_alive = true; c_alive = false;
    Aaron_shoots2(b_alive, c_alive);
    
    cout << "Press any key to continue...\n\n";
}

// ==========================================
// Strategy 2 Simulation Function
// ==========================================
void run_strategy2_simulation(int& aaron_wins, int& bob_wins, int& charlie_wins) {
    aaron_wins = 0;
    bob_wins = 0;
    charlie_wins = 0;

    for (int i = 0; i < TOTAL_RUNS; ++i) {
        bool a_alive = true;
        bool b_alive = true;
        bool c_alive = true;

        // Loop until only one man is left standing
        while ((a_alive && b_alive) || (a_alive && c_alive) || (b_alive && c_alive)) {
            // 1. Aaron's turn (Strategy 2)
            if (a_alive) {
                // Invoke Aaron's strategy 2 turn.
                if (b_alive && c_alive) {
                    // Intentionally miss first shot when both are alive
                    // No change to b_alive or c_alive
                } else if (c_alive) {
                    if (rand() % 100 < AARON_ACCURACY) c_alive = false;
                } else if (b_alive) {
                    if (rand() % 100 < AARON_ACCURACY) b_alive = false;
                }
            }

            // 2. Bob's turn
            if (b_alive) {
                if (c_alive) {
                    if (rand() % 100 < BOB_ACCURACY) c_alive = false;
                } else if (a_alive) {
                    if (rand() % 100 < BOB_ACCURACY) a_alive = false;
                }
            }

            // 3. Charlie's turn (Charlie never misses, 100% accuracy)
            if (c_alive) {
                if (b_alive) {
                    b_alive = false; // Charlie shoots Bob first (most accurate)
                } else if (a_alive) {
                    a_alive = false;
                }
            }
        }

        // Tally the winner
        if (a_alive) aaron_wins++;
        else if (b_alive) bob_wins++;
        else if (c_alive) charlie_wins++;
    }

    // Output results matching rubric format
    cout << "Aaron won " << aaron_wins << "/" << TOTAL_RUNS << " duels or " 
         << (static_cast<double>(aaron_wins) / TOTAL_RUNS) * 100 << "%\n";
    cout << "Bob won " << bob_wins << "/" << TOTAL_RUNS << " duels or " 
         << (static_cast<double>(bob_wins) / TOTAL_RUNS) * 100 << "%\n";
    cout << "Charlie won " << charlie_wins << "/" << TOTAL_RUNS << " duels or " 
         << (static_cast<double>(charlie_wins) / TOTAL_RUNS) * 100 << "%\n";
}
//This concludes Brooks' part of the assignment.