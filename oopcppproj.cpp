#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <sstream>
#include <algorithm>
#include <stdexcept>
#include <iomanip>
using namespace std;

// ===================== UTILITY FUNCTIONS =====================

string getCurrentTimestamp() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    stringstream ss;
    ss << setw(2) << setfill('0') << ltm->tm_mday << "/"
       << setw(2) << setfill('0') << (1 + ltm->tm_mon) << "/"
       << (1900 + ltm->tm_year) << " "
       << setw(2) << setfill('0') << ltm->tm_hour << ":"
       << setw(2) << setfill('0') << ltm->tm_min << ":"
       << setw(2) << setfill('0') << ltm->tm_sec;
    return ss.str();
}

string getCurrentDate() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    stringstream ss;
    ss << setw(2) << setfill('0') << ltm->tm_mday << "/"
       << setw(2) << setfill('0') << (1 + ltm->tm_mon) << "/"
       << (1900 + ltm->tm_year);
    return ss.str();
}

// Basic XOR encryption for passwords
string xorEncrypt(const string& text, char key = 'K') {
    string result = text;
    for (char& c : result) c ^= key;
    return result;
}

void logSession(const string& who, const string& role) {
    ofstream f("session_log.txt", ios::app);
    f << "[" << getCurrentTimestamp() << "] " << role << " logged in: " << who << endl;
}

void validateIntInput(int& val, int minVal, int maxVal) {
    while (!(cin >> val) || val < minVal || val > maxVal) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "   Invalid! Enter a number between " << minVal << " and " << maxVal << ": ";
    }
}

void printSeparator() {
    cout << "============================================\n";
}

// ===================== BASE CLASS =====================
class User {
protected:
    string name, branch, prn, contact;
    int age;
public:
    virtual void menu() = 0;
    virtual ~User() {}
};

// ===================== QUOTES =====================
void showQuote() {
    vector<string> q = {
        "Believe you can and you're halfway there.",
        "Your mental health is a priority.",
        "Small steps lead to big success.",
        "You are stronger than you think.",
        "Stay positive and keep learning.",
        "Every day is a fresh start.",
        "Success is the sum of small efforts repeated.",
        "The secret of getting ahead is getting started.",
        "Don't watch the clock; do what it does. Keep going.",
        "Push yourself, because no one else is going to do it for you."
    };
    srand(time(0));
    cout << "\n Thought: " << q[rand() % q.size()] << endl;
}

// ===================== COURSE DATA =====================

// OOP
string oopObj[6] = {
    "Understand principles of OOP (Encapsulation, Inheritance, Polymorphism, Abstraction)",
    "Learn class and object design",
    "Understand constructors and destructors",
    "Implement inheritance and function overriding",
    "Learn operator overloading",
    "Apply OOP concepts using C++"
};
string oopCO[10] = {
    "Can you design classes and objects effectively?",
    "Can you apply inheritance in programs?",
    "Can you use polymorphism and overriding?",
    "Can you implement encapsulation properly?",
    "Can you write reusable code?",
    "Can you debug OOP programs?",
    "Can you use constructors and destructors?",
    "Can you apply abstraction concepts?",
    "Can you handle real-world problems using OOP?",
    "Can you optimize object-oriented programs?"
};
string oopFB[10] = {
    "Rate teaching clarity.",
    "Rate understanding of concepts.",
    "Rate interaction in class.",
    "Rate doubt solving.",
    "Rate practical examples.",
    "Rate assignments quality.",
    "Rate pace of teaching.",
    "Rate study materials.",
    "Rate your interest level.",
    "Rate overall satisfaction."
};

// DAA
string daaObj[6] = {
    "Understand basic data structures",
    "Learn algorithm design techniques",
    "Analyze time and space complexity",
    "Study sorting and searching algorithms",
    "Learn graph and tree algorithms",
    "Develop problem-solving skills"
};
string daaCO[10] = {
    "Can you analyze algorithm efficiency?",
    "Can you use Big-O notation?",
    "Can you implement sorting algorithms?",
    "Can you apply searching techniques?",
    "Can you use trees effectively?",
    "Can you work with graphs?",
    "Can you choose optimal algorithms?",
    "Can you solve complex problems?",
    "Can you optimize solutions?",
    "Can you apply algorithms in real-world problems?"
};
string daaFB[10] = {
    "Rate clarity of teaching.",
    "Rate explanation of algorithms.",
    "Rate understanding of complexity.",
    "Rate interaction level.",
    "Rate doubt solving.",
    "Rate assignments.",
    "Rate practical examples.",
    "Rate pace of teaching.",
    "Rate your interest level.",
    "Rate overall satisfaction."
};

// DBMS
string dbmsObj[6] = {
    "Understand DBMS fundamentals",
    "Learn ER and EER modeling",
    "Understand relational model and SQL",
    "Learn normalization techniques",
    "Study transaction management",
    "Understand indexing and hashing"
};
string dbmsCO[10] = {
    "Can you design ER diagrams?",
    "Can you write SQL queries?",
    "Can you normalize tables?",
    "Can you implement relational models?",
    "Can you manage transactions?",
    "Can you apply ACID properties?",
    "Can you optimize queries?",
    "Can you handle database security?",
    "Can you design real-world databases?",
    "Can you troubleshoot database issues?"
};
string dbmsFB[10] = {
    "Rate teaching clarity.",
    "Rate SQL explanation.",
    "Rate practical sessions.",
    "Rate interaction.",
    "Rate doubt solving.",
    "Rate assignments.",
    "Rate study materials.",
    "Rate pace of teaching.",
    "Rate your interest level.",
    "Rate overall satisfaction."
};

// P&S
string psObj[6] = {
    "Understand probability concepts",
    "Learn random variables",
    "Study statistical measures",
    "Learn regression and correlation",
    "Understand hypothesis testing",
    "Apply statistics in real-world data"
};
string psCO[10] = {
    "Can you solve probability problems?",
    "Can you use statistical formulas?",
    "Can you analyze data?",
    "Can you apply distributions?",
    "Can you use regression techniques?",
    "Can you perform hypothesis testing?",
    "Can you interpret data correctly?",
    "Can you solve real-world problems?",
    "Can you apply statistical tools?",
    "Can you make data-driven decisions?"
};
string psFB[10] = {
    "Rate teaching clarity.",
    "Rate explanation of formulas.",
    "Rate understanding of concepts.",
    "Rate interaction.",
    "Rate doubt solving.",
    "Rate examples used.",
    "Rate assignments.",
    "Rate pace of teaching.",
    "Rate your interest level.",
    "Rate overall satisfaction."
};

// CS
string csObj[6] = {
    "Understand computer system basics",
    "Learn operating system concepts",
    "Study process management",
    "Understand memory management",
    "Learn file systems",
    "Study system security"
};
string csCO[10] = {
    "Can you explain OS concepts?",
    "Can you apply scheduling algorithms?",
    "Can you manage processes?",
    "Can you understand memory allocation?",
    "Can you handle file systems?",
    "Can you identify security issues?",
    "Can you analyze system performance?",
    "Can you troubleshoot OS problems?",
    "Can you apply OS concepts practically?",
    "Can you optimize system resources?"
};
string csFB[10] = {
    "Rate teaching clarity.",
    "Rate explanation of OS concepts.",
    "Rate practical understanding.",
    "Rate interaction.",
    "Rate doubt solving.",
    "Rate assignments.",
    "Rate study materials.",
    "Rate pace of teaching.",
    "Rate your interest level.",
    "Rate overall satisfaction."
};

// ===================== MCQ QUIZ DATA =====================
struct Question {
    string q, a, b, c, d;
    char ans;
};

Question oopQuiz[5] = {
    {"What is encapsulation?", "Hiding data", "Inheriting class", "Overloading", "Polymorphism", 'A'},
    {"Which keyword is used for inheritance in C++?", "extends", "inherits", ":", "->", 'C'},
    {"What is a constructor?", "A destructor", "Auto-called function on object creation", "A pointer", "An operator", 'B'},
    {"Virtual function supports?", "Encapsulation", "Abstraction", "Polymorphism", "Inheritance", 'C'},
    {"Which is NOT an OOP principle?", "Encapsulation", "Compilation", "Inheritance", "Polymorphism", 'B'}
};
Question daaQuiz[5] = {
    {"Big-O of binary search?", "O(n)", "O(log n)", "O(n^2)", "O(1)", 'B'},
    {"Which is a divide & conquer algorithm?", "Bubble Sort", "Merge Sort", "Linear Search", "Insertion Sort", 'B'},
    {"Worst case of Quick Sort?", "O(n log n)", "O(log n)", "O(n^2)", "O(n)", 'C'},
    {"DFS uses which structure?", "Queue", "Array", "Stack", "Heap", 'C'},
    {"Greedy algorithm example?", "Merge Sort", "Dijkstra", "Binary Search", "BFS", 'B'}
};
Question dbmsQuiz[5] = {
    {"Full form of DBMS?", "Data Base Management System", "Data Basis Management System", "Dynamic Base Management", "None", 'A'},
    {"Which is a DDL command?", "SELECT", "INSERT", "CREATE", "UPDATE", 'C'},
    {"ACID stands for?", "Atomic Consistent Isolated Durable", "All Correct In DB", "Atomic Correct Insert Delete", "None", 'A'},
    {"Primary key can be?", "NULL", "Duplicate", "Unique and Not Null", "Any value", 'C'},
    {"1NF means?", "No repeating groups", "No null values", "No foreign key", "No primary key", 'A'}
};
Question psQuiz[5] = {
    {"P(A or B) = ?", "P(A)+P(B)", "P(A)+P(B)-P(A^B)", "P(A)*P(B)", "None", 'B'},
    {"Mean of 2,4,6,8?", "4", "5", "6", "3", 'B'},
    {"Standard deviation is?", "Square of variance", "Square root of variance", "Mean deviation", "None", 'B'},
    {"P(certain event)?", "0", "0.5", "1", "-1", 'C'},
    {"Normal distribution is?", "Skewed", "Symmetric bell curve", "Uniform", "None", 'B'}
};
Question csQuiz[5] = {
    {"OS stands for?", "Open System", "Operating System", "Optical System", "None", 'B'},
    {"Which is NOT an OS?", "Linux", "Windows", "Oracle", "MacOS", 'C'},
    {"Deadlock requires?", "Mutual exclusion", "Only preemption", "No waiting", "None", 'A'},
    {"Virtual memory uses?", "RAM only", "Hard disk as RAM extension", "CPU cache", "None", 'B'},
    {"FCFS stands for?", "First Come First Served", "Fast CPU First Served", "First Copy File System", "None", 'A'}
};

// ===================== SHOW OBJECTIVES HELPER =====================
void showObjectives(int s) {
    string sub[5] = {"OOP", "DAA", "DBMS", "P&S", "CS"};
    string icon[5] = {"", "", "", "", ""};
    string* obj;
    if (s == 1) obj = oopObj;
    if (s == 2) obj = daaObj;
    if (s == 3) obj = dbmsObj;
    if (s == 4) obj = psObj;
    if (s == 5) obj = csObj;

    printSeparator();
    cout << "  " << icon[s - 1] << "  COURSE OBJECTIVES - " << sub[s - 1] << "\n";
    printSeparator();
    for (int i = 0; i < 6; i++) cout << "  " << i + 1 << ". " << obj[i] << "\n";
    printSeparator();
}

// ===================== AUTH SYSTEM =====================
bool registerUser(const string& id, const string& password, const string& role) {
    try {
        string filename = role + "_auth.txt";
        // Check if already exists
        ifstream fin(filename);
        string line;
        while (getline(fin, line)) {
            
            if (line.find(id + ",") == 0) {
                fin.close();
                return false; // Already registered
            }
        }
        fin.close();
        ofstream f(filename, ios::app);
        if (!f) throw runtime_error("Cannot open auth file for writing.");
        f << id << "," << xorEncrypt(password) << endl;
        return true;
    } catch (exception& e) {
        cout << "   Error: " << e.what() << endl;
        return false;
    }
}

bool loginUser(const string& id, const string& password, const string& role) {
    try {
        string filename = role + "_auth.txt";
        ifstream f(filename);
        if (!f) throw runtime_error("Auth file not found. Please register first.");
        string line;
        while (getline(f, line)) {
            size_t pos = line.find(",");
            if (pos == string::npos) continue;
            string fid = line.substr(0, pos);
            string fpwd = line.substr(pos + 1);
            if (fid == id && fpwd == xorEncrypt(password)) return true;
        }
        return false;
    } catch (exception& e) {
        cout << "   Error: " << e.what() << endl;
        return false;
    }
}

bool changePassword(const string& id, const string& oldPwd, const string& newPwd, const string& role) {
    try {
        string filename = role + "_auth.txt";
        ifstream fin(filename);
        if (!fin) throw runtime_error("Auth file not found.");
        vector<string> lines;
        string line;
        bool found = false;
        while (getline(fin, line)) {
            size_t pos = line.find(",");
            if (pos != string::npos) {
                string fid = line.substr(0, pos);
                string fpwd = line.substr(pos + 1);
                if (fid == id && fpwd == xorEncrypt(oldPwd)) {
                    lines.push_back(id + "," + xorEncrypt(newPwd));
                    found = true;
                    continue;
                }
            }
            lines.push_back(line);
        }
        fin.close();
        if (!found) return false;
        ofstream fout(filename);
        for (auto& l : lines) fout << l << endl;
        return true;
    } catch (exception& e) {
        cout << "   Error: " << e.what() << endl;
        return false;
    }
}

// ===================== STUDENT =====================
class Student : public User {

    int getPoints() {
        try {
            ifstream f(prn + "_points.txt");
            int p = 0;
            if (f) f >> p;
            return p;
        } catch (...) { return 0; }
    }

    void updatePoints(int p) {
        try {
            int total = getPoints() + p;
            ofstream f(prn + "_points.txt");
            if (!f) throw runtime_error("Cannot update points file.");
            f << total;
        } catch (exception& e) {
            cout << "   " << e.what() << endl;
        }
    }

    // ---- WELLNESS ----
    void wellness() {
        try {
            int s = 0, a;
            printSeparator();
            cout << "            MINDSET CHECK-IN             \n";
            printSeparator();
            string q[5] = {
                "How is your stress level? (1-5)",
                "Are you sleeping well? (1-5)",
                "Do you feel motivated? (1-5)",
                "Do you talk about feelings? (1-5)",
                "Do you relax enough? (1-5)"
            };
            for (int i = 0; i < 5; i++) {
                cout << "  >> " << q[i] << ": ";
                validateIntInput(a, 1, 5);
                s += a;
            }
            ofstream f("wellness.txt", ios::app);
            if (!f) throw runtime_error("Cannot write wellness data.");
            f << name << "," << prn << "," << s << "," << getCurrentDate() << endl;

            cout << "\n--------------------------------------------\n";
            cout << "               RESULT\n";
            cout << "--------------------------------------------\n";
            if (s <= 10) cout << "    High Stress - Please seek support!\n";
            else if (s <= 18) cout << "    Moderate - Keep maintaining balance.\n";
            else cout << "    Healthy Mindset - Keep it up!\n";
            printSeparator();

            // Daily mood log
            ofstream mf(prn + "_mood.txt", ios::app);
            mf << getCurrentDate() << "," << s << endl;
        } catch (exception& e) {
            cout << "   Error in wellness check: " << e.what() << endl;
        }
    }

    // ---- MOOD HISTORY / STRESS GRAPH ----
    void moodHistory() {
        try {
            printSeparator();
            cout << "        STRESS HISTORY (Bar Chart)        \n";
            printSeparator();
            ifstream f(prn + "_mood.txt");
            if (!f) throw runtime_error("No mood history found.");
            string line;
            bool found = false;
            while (getline(f, line)) {
                size_t pos = line.find(",");
                if (pos == string::npos) continue;
                string date = line.substr(0, pos);
                int score = stoi(line.substr(pos + 1));
                cout << "  " << date << " | ";
                for (int i = 0; i < score; i++) cout << "█";
                cout << " (" << score << "/25)\n";
                found = true;
            }
            if (!found) cout << "  ℹ  No history yet. Complete a check-in first.\n";
            printSeparator();
        } catch (exception& e) {
            cout << "   " << e.what() << endl;
        }
    }

    // ---- BREATHING EXERCISE ----
    void breathingExercise() {
        try {
            printSeparator();
            cout << "         GUIDED BREATHING EXERCISE        \n";
            printSeparator();
            cout << "  This exercise will guide you through\n";
            cout << "  4-7-8 breathing technique.\n";
            cout << "--------------------------------------------\n";
            cout << "  Press ENTER to start...";
            cin.ignore(); cin.get();

            for (int round = 1; round <= 3; round++) {
                cout << "\n   Round " << round << " of 3\n";
                cout << "  INHALE for 4 seconds...\n";
                for (int i = 1; i <= 4; i++) { cout << "    " << i << "...\n"; }
                cout << "  HOLD for 7 seconds...\n";
                for (int i = 1; i <= 7; i++) { cout << "    " << i << "...\n"; }
                cout << "  EXHALE for 8 seconds...\n";
                for (int i = 1; i <= 8; i++) { cout << "    " << i << "...\n"; }
                cout << "   Round " << round << " complete!\n";
            }
            cout << "\n   Exercise complete! You should feel calmer.\n";
            printSeparator();
            updatePoints(10);
            cout << "   +10 points for completing breathing exercise!\n";
        } catch (exception& e) {
            cout << "   " << e.what() << endl;
        }
    }

    // ---- MENTAL HEALTH TIPS ----
    void mentalHealthTips() {
        printSeparator();
        cout << "        MENTAL HEALTH TIPS LIBRARY          \n";
        printSeparator();
        cout << "  1.  Sleep 7-8 hours daily.\n";
        cout << "  2.  Eat nutritious meals regularly.\n";
        cout << "  3.  Exercise at least 30 mins/day.\n";
        cout << "  4.  Stay connected with friends & family.\n";
        cout << "  5.  Take breaks during long study sessions.\n";
        cout << "  6.  Limit social media usage.\n";
        cout << "  7.  Practice gratitude - write 3 things daily.\n";
        cout << "  8.  Avoid comparing yourself to others.\n";
        cout << "  9.  Set realistic goals and celebrate wins.\n";
        cout << "  10. Seek help - talking is a strength.\n";
        cout << "--------------------------------------------\n";
        cout << "  🆘  EMERGENCY HELPLINES:\n";
        cout << "  • iCall (India): 9152987821\n";
        cout << "  • Vandrevala Foundation: 1860-2662-345\n";
        cout << "  • NIMHANS: 080-46110007\n";
        cout << "  • Snehi: 044-24640050\n";
        printSeparator();
    }

    // ---- PEER SUPPORT FORUM ----
    void peerForum() {
        try {
            printSeparator();
            cout << "        PEER SUPPORT FORUM (Anonymous)    \n";
            printSeparator();
            cout << "  1. Post anonymous message\n";
            cout << "  2. Read peer messages\n";
            cout << "  Choice: ";
            int c; validateIntInput(c, 1, 2);
            if (c == 1) {
                string msg;
                cin.ignore();
                cout << "  Your message (anonymous): ";
                getline(cin, msg);
                ofstream f("peer_forum.txt", ios::app);
                if (!f) throw runtime_error("Cannot write to forum.");
                f << "[" << getCurrentDate() << "] Anonymous: " << msg << endl;
                cout << "   Message posted!\n";
            } else {
                ifstream f("peer_forum.txt");
                if (!f) { cout << "  ℹ  No messages yet. Be the first!\n"; return; }
                string line; bool found = false;
                while (getline(f, line)) { cout << "  " << line << "\n"; found = true; }
                if (!found) cout << "  ℹ  No messages yet.\n";
            }
            printSeparator();
        } catch (exception& e) {
            cout << "   " << e.what() << endl;
        }
    }

    // ---- WELLNESS TASKS ----
    void tasks() {
        try {
            printSeparator();
            cout << "           WELLNESS TASKS                \n";
            printSeparator();
            cout << "  No. | Task                    | Points\n";
            cout << "  ----|-------------------------|--------\n";
            cout << "   1  | Walk 15 minutes         |  +10\n";
            cout << "   2  | Meditate for 10 minutes |  +15\n";
            cout << "   3  | Talk to a friend        |  +10\n";
            cout << "   4  | Read a book (30 min)    |  +20\n";
            cout << "   5  | Exercise / Workout      |  +25\n";
            cout << "   6  | Practice deep breathing |  +10\n";
            cout << "   7  | Journal your thoughts   |  +15\n";
            printSeparator();

            int taskPoints[7] = {10, 15, 10, 20, 25, 10, 15};
            string taskNames[7] = {
                "Walk 15 minutes", "Meditate for 10 minutes",
                "Talk to a friend", "Read a book (30 min)",
                "Exercise / Workout", "Practice deep breathing",
                "Journal your thoughts"
            };
            cout << "  Select Task (1-7): ";
            int c; validateIntInput(c, 1, 7);
            cout << "--------------------------------------------\n";
            cout << "  Selected: " << taskNames[c - 1] << "\n";
            char y;
            cout << "  Have you completed this task? (y/n): "; cin >> y;
            cout << "--------------------------------------------\n";
            if (y == 'y' || y == 'Y') {
                updatePoints(taskPoints[c - 1]);
                cout << "   Great job! +" << taskPoints[c - 1] << " points added!\n";
                cout << "   Total Points: " << getPoints() << "\n";

                // Streak update
                ofstream sf(prn + "_streak.txt", ios::app);
                sf << getCurrentDate() << endl;
            } else {
                cout << "   No worries! Try to complete it later.\n";
            }
            printSeparator();
        } catch (exception& e) {
            cout << "   " << e.what() << endl;
        }
    }

    // ---- COUNSELLOR BOOKING ----
    void book() {
        try {
            printSeparator();
            cout << "         BOOK COUNSELLOR SLOT            \n";
            printSeparator();
            vector<string> slots = {
                "Mon  | 10:30 AM - 11:30 AM",
                "Tue  | 12:00 PM -  1:00 PM",
                "Wed  |  2:00 PM -  3:00 PM",
                "Thu  |  3:00 PM -  4:00 PM",
                "Fri  | 11:00 AM - 12:00 PM",
                "Sat  |  9:00 AM - 10:00 AM"
            };
            for (int i = 0; i < 6; i++) cout << "  " << i + 1 << ". " << slots[i] << endl;
            cout << "--------------------------------------------\n";
            cout << "  Select Slot (1-6): ";
            int c; validateIntInput(c, 1, 6);
            ofstream f("booking.txt", ios::app);
            if (!f) throw runtime_error("Cannot write booking data.");
            f << name << " [" << prn << "] -> " << slots[c - 1] << " | " << getCurrentTimestamp() << endl;
            cout << "   Slot booked: " << slots[c - 1] << "\n";
            printSeparator();
        } catch (exception& e) {
            cout << "   " << e.what() << endl;
        }
    }

    // ---- VIEW TEACHER SUGGESTIONS ----
    void viewSuggestions() {
        try {
            printSeparator();
            cout << "         TEACHER SUGGESTIONS             \n";
            printSeparator();
            string sub[5] = {"OOP", "DAA", "DBMS", "P&S", "CS"};
            bool found = false;
            for (int i = 0; i < 5; i++) {
                string filename = prn + "_" + sub[i] + "_Suggestion.txt";
                ifstream f(filename);
                if (f) {
                    string line; bool hasContent = false; string buffer = "";
                    while (getline(f, line)) { if (!line.empty()) { buffer += line + "\n"; hasContent = true; } }
                    if (hasContent) {
                        cout << "\n   Subject: " << sub[i] << "\n";
                        cout << "  -------------------------------------\n";
                        cout << buffer;
                        found = true;
                    }
                }
            }
            if (!found) cout << "\n  ℹ  No suggestions from teachers yet.\n";
            cout << "\n";
            printSeparator();
        } catch (exception& e) {
            cout << "   " << e.what() << endl;
        }
    }

    // ---- SUBJECT ASSESSMENT ----
    void subject() {
        try {
            printSeparator();
            cout << "         SUBJECT ASSESSMENT               \n";
            printSeparator();
            cout << "  1. OOP\n  2. DAA\n  3. DBMS\n  4. P&S\n  5. CS\n";
            cout << "--------------------------------------------\n";
            cout << "  Select Subject: ";
            int s; validateIntInput(s, 1, 5);

            string sub[5] = {"OOP", "DAA", "DBMS", "P&S", "CS"};
            ofstream coa(sub[s - 1] + "_COA.txt", ios::app);
            ofstream fb(sub[s - 1] + "_Feedback.txt", ios::app);
            if (!coa || !fb) throw runtime_error("Cannot open assessment files.");

            string* co, *fbb;
            if (s == 1) { co = oopCO; fbb = oopFB; }
            if (s == 2) { co = daaCO; fbb = daaFB; }
            if (s == 3) { co = dbmsCO; fbb = dbmsFB; }
            if (s == 4) { co = psCO;  fbb = psFB;  }
            if (s == 5) { co = csCO;  fbb = csFB;  }

            showObjectives(s);

            printSeparator();
            cout << "       COURSE OUTCOME ASSESSMENT          \n";
            cout << "     Subject: " << sub[s - 1] << "\n";
            printSeparator();
            cout << "  Rate each outcome from 1 (Poor) to 10 (Excellent)\n";
            cout << "--------------------------------------------\n";

            int x;
            for (int i = 0; i < 10; i++) {
                cout << "  Q" << i + 1 << ". " << co[i] << "\n";
                cout << "       Rating (1-10): ";
                validateIntInput(x, 1, 10);
                coa << name << "," << prn << "," << co[i] << "," << x << "," << getCurrentDate() << endl;
                if (x < 6) {
                    ofstream sug(prn + "_" + sub[s - 1] + "_Suggestion.txt", ios::app);
                    sug << "[Auto] Needs Improvement: " << co[i] << endl;
                }
            }

            printSeparator();
            cout << "       COURSE FEEDBACK RATING             \n";
            cout << "     Subject: " << sub[s - 1] << "\n";
            printSeparator();
            cout << "  Rate each aspect from 1 (Poor) to 10 (Excellent)\n";
            cout << "--------------------------------------------\n";

            for (int i = 0; i < 10; i++) {
                cout << "  Q" << i + 1 << ". " << fbb[i] << "\n";
                cout << "       Rating (1-10): ";
                validateIntInput(x, 1, 10);
                fb << name << "," << prn << "," << fbb[i] << "," << x << "," << getCurrentDate() << endl;
            }
            cout << "\n   Assessment submitted successfully!\n";
            printSeparator();
        } catch (exception& e) {
            cout << "   Error in assessment: " << e.what() << endl;
        }
    }

    // ---- MCQ QUIZ ----
    void takeQuiz() {
        try {
            printSeparator();
            cout << "         SUBJECT-WISE MCQ QUIZ            \n";
            printSeparator();
            cout << "  1. OOP\n  2. DAA\n  3. DBMS\n  4. P&S\n  5. CS\n";
            cout << "--------------------------------------------\n";
            cout << "  Select Subject: ";
            int s; validateIntInput(s, 1, 5);

            string sub[5] = {"OOP", "DAA", "DBMS", "P&S", "CS"};
            Question* quiz;
            if (s == 1) quiz = oopQuiz;
            else if (s == 2) quiz = daaQuiz;
            else if (s == 3) quiz = dbmsQuiz;
            else if (s == 4) quiz = psQuiz;
            else quiz = csQuiz;

            int score = 0;
            printSeparator();
            cout << "       QUIZ: " << sub[s - 1] << " (5 Questions)\n";
            printSeparator();

            for (int i = 0; i < 5; i++) {
                cout << "\n  Q" << i + 1 << ". " << quiz[i].q << "\n";
                cout << "    A. " << quiz[i].a << "\n";
                cout << "    B. " << quiz[i].b << "\n";
                cout << "    C. " << quiz[i].c << "\n";
                cout << "    D. " << quiz[i].d << "\n";
                cout << "  Your Answer (A/B/C/D): ";
                char ans; cin >> ans;
                ans = toupper(ans);
                if (ans == quiz[i].ans) { cout << "   Correct!\n"; score++; }
                else cout << "   Wrong! Correct: " << quiz[i].ans << "\n";
            }
            printSeparator();
            cout << "   Quiz Score: " << score << "/5\n";
            cout << "--------------------------------------------\n";
            if (score == 5) cout << "   Perfect Score! Amazing!\n";
            else if (score >= 3) cout << "   Good job! Keep practicing.\n";
            else cout << "   Review " << sub[s - 1] << " concepts and try again.\n";
            printSeparator();

            // Save quiz result
            ofstream f(prn + "_quiz.txt", ios::app);
            if (!f) throw runtime_error("Cannot save quiz result.");
            f << sub[s - 1] << "," << score << "/5," << getCurrentTimestamp() << endl;
            updatePoints(score * 5);
            cout << "   +" << score * 5 << " points earned from quiz!\n";
        } catch (exception& e) {
            cout << "   Quiz error: " << e.what() << endl;
        }
    }

    // ---- STUDY PLANNER ----
    void studyPlanner() {
        try {
            printSeparator();
            cout << "           STUDY PLANNER                 \n";
            printSeparator();
            cout << "  1. Add Study Goal\n  2. View Goals\n  3. Mark Goal Complete\n";
            cout << "  Choice: ";
            int c; validateIntInput(c, 1, 3);
            string filename = prn + "_goals.txt";

            if (c == 1) {
                string topic, deadline;
                cin.ignore();
                cout << "  Topic/Subject: "; getline(cin, topic);
                cout << "  Deadline (DD/MM/YYYY): "; cin >> deadline;
                ofstream f(filename, ios::app);
                if (!f) throw runtime_error("Cannot save goal.");
                f << "[PENDING] " << topic << " | Deadline: " << deadline << " | Added: " << getCurrentDate() << endl;
                cout << "   Goal added!\n";
            } else if (c == 2) {
                ifstream f(filename);
                if (!f) { cout << "  ℹ  No goals yet. Add one!\n"; return; }
                string line; int idx = 1; bool found = false;
                while (getline(f, line)) { cout << "  " << idx++ << ". " << line << "\n"; found = true; }
                if (!found) cout << "  ℹ  No goals found.\n";
            } else {
                ifstream fin(filename);
                if (!fin) { cout << "  ℹ  No goals yet.\n"; return; }
                vector<string> lines; string line;
                while (getline(fin, line)) lines.push_back(line);
                fin.close();
                for (int i = 0; i < (int)lines.size(); i++)
                    cout << "  " << i + 1 << ". " << lines[i] << "\n";
                cout << "  Mark which goal as complete (number): ";
                int idx; validateIntInput(idx, 1, (int)lines.size());
                string& goal = lines[idx - 1];
                if (goal.find("[PENDING]") != string::npos)
                    goal.replace(goal.find("[PENDING]"), 9, "[DONE]   ");
                ofstream fout(filename);
                for (auto& l : lines) fout << l << "\n";
                cout << "   Marked as complete!\n";
                updatePoints(15);
                cout << "   +15 points for completing goal!\n";
            }
            printSeparator();
        } catch (exception& e) {
            cout << "   " << e.what() << endl;
        }
    }

    // ---- NOTES ----
    void subjectNotes() {
        try {
            printSeparator();
            cout << "           SUBJECT NOTES                 \n";
            printSeparator();
            cout << "  1. OOP\n  2. DAA\n  3. DBMS\n  4. P&S\n  5. CS\n";
            cout << "  Select Subject: ";
            int s; validateIntInput(s, 1, 5);
            string sub[5] = {"OOP", "DAA", "DBMS", "P&S", "CS"};
            cout << "--------------------------------------------\n";
            cout << "  1. Add Note\n  2. View Notes\n  Choice: ";
            int c; validateIntInput(c, 1, 2);
            string filename = prn + "_" + sub[s - 1] + "_notes.txt";
            if (c == 1) {
                string note; cin.ignore();
                cout << "  Enter your note: "; getline(cin, note);
                ofstream f(filename, ios::app);
                if (!f) throw runtime_error("Cannot save note.");
                f << "[" << getCurrentTimestamp() << "] " << note << endl;
                cout << "   Note saved!\n";
            } else {
                ifstream f(filename);
                if (!f) { cout << "  ℹ  No notes for " << sub[s - 1] << " yet.\n"; return; }
                string line; bool found = false;
                while (getline(f, line)) { cout << "  " << line << "\n"; found = true; }
                if (!found) cout << "  ℹ  No notes found.\n";
            }
            printSeparator();
        } catch (exception& e) {
            cout << "   " << e.what() << endl;
        }
    }

    // ---- SYLLABUS TRACKER ----
    void syllabusTracker() {
        try {
            printSeparator();
            cout << "        SYLLABUS TRACKER                 \n";
            printSeparator();
            string sub[5] = {"OOP", "DAA", "DBMS", "P&S", "CS"};
            string topics[5][6] = {
                {"Classes & Objects", "Inheritance", "Polymorphism", "Encapsulation", "Operator Overloading", "Templates"},
                {"Sorting Algorithms", "Graph Algorithms", "Dynamic Programming", "Greedy Algorithms", "Divide & Conquer", "Complexity Analysis"},
                {"ER Modeling", "SQL Basics", "Normalization", "Transactions", "Indexing", "PL/SQL"},
                {"Probability Basics", "Random Variables", "Distributions", "Regression", "Correlation", "Hypothesis Testing"},
                {"OS Basics", "Process Management", "Memory Management", "File Systems", "Scheduling", "Deadlock"}
            };
            cout << "  Select Subject:\n";
            for (int i = 0; i < 5; i++) cout << "  " << i + 1 << ". " << sub[i] << "\n";
            cout << "  Choice: ";
            int s; validateIntInput(s, 1, 5);

            string filename = prn + "_" + sub[s - 1] + "_syllabus.txt";
            // Load completed topics
            vector<bool> done(6, false);
            ifstream fin(filename);
            string line;
            while (getline(fin, line)) {
                for (int i = 0; i < 6; i++)
                    if (line == topics[s - 1][i]) done[i] = true;
            }
            fin.close();

            printSeparator();
            cout << "  " << sub[s - 1] << " Syllabus:\n";
            for (int i = 0; i < 6; i++)
                cout << "  " << i + 1 << ". [" << (done[i] ? "" : " ") << "] " << topics[s - 1][i] << "\n";
            cout << "--------------------------------------------\n";
            cout << "  Mark topic as done (1-6, 0 to exit): ";
            int t; validateIntInput(t, 0, 6);
            if (t > 0) {
                done[t - 1] = true;
                ofstream fout(filename);
                for (int i = 0; i < 6; i++) if (done[i]) fout << topics[s - 1][i] << "\n";
                cout << "   Topic marked complete!\n";
                updatePoints(10);
                cout << "   +10 points!\n";
            }
            printSeparator();
        } catch (exception& e) {
            cout << "   " << e.what() << endl;
        }
    }

    // ---- GPA CALCULATOR ----
    void gpaCalculator() {
        try {
            printSeparator();
            cout << "         GPA / MARKS CALCULATOR          \n";
            printSeparator();
            string sub[5] = {"OOP", "DAA", "DBMS", "P&S", "CS"};
            float total = 0;
            cout << "  Enter marks out of 100 for each subject:\n";
            cout << "--------------------------------------------\n";
            for (int i = 0; i < 5; i++) {
                float m;
                cout << "  " << sub[i] << ": ";
                while (!(cin >> m) || m < 0 || m > 100) {
                    cin.clear(); cin.ignore(10000, '\n');
                    cout << "   Enter valid marks (0-100): ";
                }
                total += m;
                // Save marks
                ofstream f(prn + "_marks.txt", ios::app);
                f << sub[i] << "," << m << "," << getCurrentDate() << endl;
            }
            float percentage = total / 5;
            float gpa = percentage / 10;

            cout << "--------------------------------------------\n";
            cout << "  Total    : " << total << " / 500\n";
            cout << "  Average  : " << fixed << setprecision(2) << percentage << "%\n";
            cout << "  GPA (10) : " << fixed << setprecision(2) << gpa << "\n";
            cout << "  Grade    : ";
            if (percentage >= 90) cout << "O (Outstanding)\n";
            else if (percentage >= 75) cout << "A+ (Excellent)\n";
            else if (percentage >= 60) cout << "A (Very Good)\n";
            else if (percentage >= 50) cout << "B (Good)\n";
            else if (percentage >= 40) cout << "C (Average)\n";
            else cout << "F (Fail)\n";
            printSeparator();
        } catch (exception& e) {
            cout << "   " << e.what() << endl;
        }
    }

    // ---- VIEW ATTENDANCE ----
    void viewAttendance() {
        try {
            printSeparator();
            cout << "         ATTENDANCE RECORD               \n";
            printSeparator();
            string sub[5] = {"OOP", "DAA", "DBMS", "P&S", "CS"};
            bool found = false;
            for (int i = 0; i < 5; i++) {
                ifstream f(sub[i] + "_attendance.txt");
                if (!f) continue;
                string line;
                int present = 0, total = 0;
                while (getline(f, line)) {
                    if (line.find(prn) != string::npos) {
                        total++;
                        if (line.find("PRESENT") != string::npos) present++;
                    }
                }
                if (total > 0) {
                    float pct = (float)present / total * 100;
                    cout << "  " << sub[i] << ": " << present << "/" << total;
                    cout << " (" << fixed << setprecision(1) << pct << "%)";
                    if (pct < 75) cout << "   Low!";
                    cout << "\n";
                    found = true;
                }
            }
            if (!found) cout << "  ℹ  No attendance records found yet.\n";
            printSeparator();
        } catch (exception& e) {
            cout << "   " << e.what() << endl;
        }
    }

    // ---- EXAM TIMETABLE ----
    void viewTimetable() {
        try {
            printSeparator();
            cout << "         EXAM TIMETABLE                  \n";
            printSeparator();
            ifstream f("timetable.txt");
            if (!f) {
                cout << "  ℹ  No timetable set by admin yet.\n";
            } else {
                string line; bool found = false;
                while (getline(f, line)) { cout << "  " << line << "\n"; found = true; }
                if (!found) cout << "  ℹ  Timetable is empty.\n";
            }
            printSeparator();
        } catch (exception& e) {
            cout << "   " << e.what() << endl;
        }
    }

    // ---- COMPLAINTS ----
    void submitComplaint() {
        try {
            printSeparator();
            cout << "         SUBMIT COMPLAINT / GRIEVANCE    \n";
            printSeparator();
            string complaint;
            cin.ignore();
            cout << "  Your Complaint: "; getline(cin, complaint);
            ofstream f("complaints.txt", ios::app);
            if (!f) throw runtime_error("Cannot save complaint.");
            f << "[" << getCurrentTimestamp() << "] PRN: " << prn << " | " << name << " | " << complaint << endl;
            cout << "   Complaint submitted successfully!\n";
            printSeparator();
        } catch (exception& e) {
            cout << "   " << e.what() << endl;
        }
    }

    // ---- VIEW ANNOUNCEMENTS ----
    void viewAnnouncements() {
        try {
            printSeparator();
            cout << "         ANNOUNCEMENTS                   \n";
            printSeparator();
            ifstream f("announcements.txt");
            if (!f) { cout << "  ℹ  No announcements yet.\n"; printSeparator(); return; }
            string line; bool found = false;
            while (getline(f, line)) { cout << "  " << line << "\n"; found = true; }
            if (!found) cout << "  ℹ  No announcements yet.\n";
            printSeparator();
        } catch (exception& e) {
            cout << "   " << e.what() << endl;
        }
    }

    // ---- LEADERBOARD & BADGES ----
    void viewLeaderboard() {
        try {
            printSeparator();
            cout << "         WELLNESS LEADERBOARD            \n";
            printSeparator();
            ifstream f("students.txt");
            if (!f) { cout << "  ℹ  No data available.\n"; return; }
            // Simple display of your points + badge
            int pts = getPoints();
            cout << "  Your PRN    : " << prn << "\n";
            cout << "  Your Points : " << pts << "\n";
            cout << "  Your Level  : ";
            if (pts >= 200) cout << " GOLD\n";
            else if (pts >= 100) cout << " SILVER\n";
            else if (pts >= 50)  cout << " BRONZE\n";
            else cout << " BEGINNER\n";
            cout << "--------------------------------------------\n";
            cout << "   BADGES EARNED:\n";
            if (pts >= 50)  cout << "   Wellness Starter\n";
            if (pts >= 100) cout << "   Health Champion\n";
            if (pts >= 150) cout << "   Mindset Master\n";
            if (pts >= 200) cout << "   Wellness Legend\n";
            // Check quiz file for quiz master badge
            ifstream qf(prn + "_quiz.txt");
            if (qf) { cout << "   Quiz Taker\n"; }
            printSeparator();
        } catch (exception& e) {
            cout << "   " << e.what() << endl;
        }
    }

    // ---- PROFILE UPDATE ----
    void updateProfile() {
        try {
            printSeparator();
            cout << "          UPDATE PROFILE                  \n";
            printSeparator();
            cout << "  Current Name   : " << name << "\n";
            cout << "  Current Branch : " << branch << "\n";
            cout << "  Current Contact: " << contact << "\n";
            cout << "--------------------------------------------\n";
            cout << "  1. Update Name\n  2. Update Branch\n  3. Update Contact\n  4. Change Password\n";
            cout << "  Choice: ";
            int c; validateIntInput(c, 1, 4);
            if (c == 1) { cin.ignore(); cout << "  New Name: "; getline(cin, name); }
            else if (c == 2) { cout << "  New Branch: "; cin >> branch; }
            else if (c == 3) { cout << "  New Contact: "; cin >> contact; }
            else if (c == 4) {
                string op, np;
                cout << "  Old Password: "; cin >> op;
                cout << "  New Password: "; cin >> np;
                if (changePassword(prn, op, np, "student"))
                    cout << "   Password changed!\n";
                else
                    cout << "   Incorrect old password.\n";
                return;
            }
            cout << "   Profile updated!\n";
            printSeparator();
        } catch (exception& e) {
            cout << "   " << e.what() << endl;
        }
    }

    // ---- QUIZ HISTORY ----
    void quizHistory() {
        try {
            printSeparator();
            cout << "         QUIZ HISTORY                    \n";
            printSeparator();
            ifstream f(prn + "_quiz.txt");
            if (!f) { cout << "  ℹ  No quiz history found.\n"; printSeparator(); return; }
            string line; bool found = false;
            while (getline(f, line)) { cout << "  " << line << "\n"; found = true; }
            if (!found) cout << "  ℹ  No quiz history yet.\n";
            printSeparator();
        } catch (exception& e) {
            cout << "   " << e.what() << endl;
        }
    }

    // ---- WEEKLY WELLNESS SUMMARY ----
    void weeklySummary() {
        try {
            printSeparator();
            cout << "         WEEKLY WELLNESS SUMMARY         \n";
            printSeparator();
            ifstream f(prn + "_mood.txt");
            if (!f) { cout << "  ℹ  No wellness data yet.\n"; printSeparator(); return; }
            string line; int total = 0, count = 0;
            while (getline(f, line)) {
                size_t pos = line.find(",");
                if (pos != string::npos) { total += stoi(line.substr(pos + 1)); count++; }
            }
            if (count == 0) { cout << "  ℹ  No data found.\n"; }
            else {
                float avg = (float)total / count;
                cout << "  Check-ins done : " << count << "\n";
                cout << "  Average Score  : " << fixed << setprecision(1) << avg << "/25\n";
                cout << "  Wellness Status: ";
                if (avg <= 10) cout << "  High Stress\n";
                else if (avg <= 18) cout << " Moderate\n";
                else cout << " Healthy\n";
            }
            cout << "  Total Points   : " << getPoints() << "\n";
            printSeparator();
        } catch (exception& e) {
            cout << "   " << e.what() << endl;
        }
    }

    // ---- DAILY LOGIN BONUS ----
    void dailyLoginBonus() {
        try {
            string filename = prn + "_lastlogin.txt";
            string today = getCurrentDate();
            ifstream fin(filename);
            string lastLogin = "";
            if (fin) getline(fin, lastLogin);
            fin.close();
            if (lastLogin != today) {
                ofstream fout(filename);
                fout << today;
                updatePoints(5);
                cout << "\n   Daily Login Bonus: +5 points! Total: " << getPoints() << "\n";
            }
        } catch (...) {}
    }

public:
    void menu() {
        try {
            showQuote();
            printSeparator();
            cout << "           STUDENT LOGIN / REGISTER      \n";
            printSeparator();
            cout << "  1. Login\n  2. Register\n  Choice: ";
            int opt; validateIntInput(opt, 1, 2);

            if (opt == 2) {
                cout << "\n--- REGISTRATION ---\n";
                cout << "  Name    : "; getline(cin >> ws, name);
                cout << "  Age     : "; validateIntInput(age, 1, 100);
                cout << "  PRN     : "; cin >> prn;
                cout << "  Branch  : "; cin >> branch;
                cout << "  Contact : "; cin >> contact;
                string pwd;
                cout << "  Password: "; cin >> pwd;
                if (registerUser(prn, pwd, "student")) {
                    ofstream sf("students.txt", ios::app);
                    sf << "--------------------------------------------" << endl;
                    sf << "Name    : " << name << endl;
                    sf << "Age     : " << age << endl;
                    sf << "PRN     : " << prn << endl;
                    sf << "Branch  : " << branch << endl;
                    sf << "Contact : " << contact << endl;
                    sf << "Joined  : " << getCurrentTimestamp() << endl;
                    sf << "--------------------------------------------" << endl;
                    cout << "   Registered successfully! Please login.\n";
                } else {
                    cout << "   PRN already exists!\n"; return;
                }
            }

            // LOGIN
            cout << "\n--- LOGIN ---\n";
            cout << "  PRN     : "; cin >> prn;
            string pwd;
            cout << "  Password: "; cin >> pwd;
            if (!loginUser(prn, pwd, "student")) {
                cout << "   Invalid PRN or Password!\n"; return;
            }

            // Load name from students.txt
            if (name.empty()) {
                ifstream sf("students.txt");
                string line, foundName = "";
                bool nextIsName = false;
                while (getline(sf, line)) {
                    if (line.find("PRN     : " + prn) != string::npos) nextIsName = true;
                    if (nextIsName && line.find("Name    : ") != string::npos) {
                        foundName = line.substr(10); break;
                    }
                }
                if (!foundName.empty()) name = foundName;
                else name = "Student";
            }

            logSession(prn, "Student");
            dailyLoginBonus();

            cout << "\n   Welcome, " << name << "!\n";
            printSeparator();

            int c;
            do {
                printSeparator();
                cout << "             STUDENT MENU               \n";
                printSeparator();
                cout << "  --- WELLNESS ---\n";
                cout << "  1.    Wellness Check-in\n";
                cout << "  2.    Wellness Tasks\n";
                cout << "  3.    View Points & Badges\n";
                cout << "  4.    Book Counsellor Slot\n";
                cout << "  5.    Mood History (Bar Chart)\n";
                cout << "  6.     Guided Breathing Exercise\n";
                cout << "  7.    Mental Health Tips\n";
                cout << "  8.    Peer Support Forum\n";
                cout << "  9.    Weekly Wellness Summary\n";
                cout << "  --- ACADEMIC ---\n";
                cout << "  10.   Subject Assessment\n";
                cout << "  11.   MCQ Quiz\n";
                cout << "  12.   View Teacher Suggestions\n";
                cout << "  13.   Study Planner\n";
                cout << "  14.   Subject Notes\n";
                cout << "  15.   Syllabus Tracker\n";
                cout << "  16.   GPA / Marks Calculator\n";
                cout << "  17.   View Attendance\n";
                cout << "  18.   View Exam Timetable\n";
                cout << "  19.   Quiz History\n";
                cout << "  --- GENERAL ---\n";
                cout << "  20.   Submit Complaint\n";
                cout << "  21.   View Announcements\n";
                cout << "  22.    Update Profile\n";
                cout << "  23.   Logout\n";
                cout << "--------------------------------------------\n";
                cout << "  Choice: ";
                validateIntInput(c, 1, 23);
                if (c == 1)  wellness();
                if (c == 2)  tasks();
                if (c == 3)  viewLeaderboard();
                if (c == 4)  book();
                if (c == 5)  moodHistory();
                if (c == 6)  breathingExercise();
                if (c == 7)  mentalHealthTips();
                if (c == 8)  peerForum();
                if (c == 9)  weeklySummary();
                if (c == 10) subject();
                if (c == 11) takeQuiz();
                if (c == 12) viewSuggestions();
                if (c == 13) studyPlanner();
                if (c == 14) subjectNotes();
                if (c == 15) syllabusTracker();
                if (c == 16) gpaCalculator();
                if (c == 17) viewAttendance();
                if (c == 18) viewTimetable();
                if (c == 19) quizHistory();
                if (c == 20) submitComplaint();
                if (c == 21) viewAnnouncements();
                if (c == 22) updateProfile();
            } while (c != 23);

            cout << "   Logged out successfully!\n";
        } catch (exception& e) {
            cout << "   Unexpected error: " << e.what() << endl;
        }
    }
};

// ===================== TEACHER =====================
class Teacher : public User {
    string subject;

    void markAttendance() {
        try {
            printSeparator();
            cout << "        MARK ATTENDANCE - " << subject << "\n";
            printSeparator();
            cout << "  Enter Student PRN  : "; string stu; cin >> stu;
            cout << "  Present/Absent (P/A): "; char status; cin >> status;
            status = toupper(status);
            if (status != 'P' && status != 'A') throw invalid_argument("Invalid status. Use P or A.");
            ofstream f(subject + "_attendance.txt", ios::app);
            if (!f) throw runtime_error("Cannot open attendance file.");
            f << stu << "," << (status == 'P' ? "PRESENT" : "ABSENT") << "," << getCurrentDate() << endl;
            cout << "   Attendance marked for PRN: " << stu << " as " << (status == 'P' ? "PRESENT" : "ABSENT") << "\n";
            printSeparator();
        } catch (exception& e) {
            cout << "   " << e.what() << endl;
        }
    }

    void postAnnouncement() {
        try {
            printSeparator();
            cout << "        POST ANNOUNCEMENT               \n";
            printSeparator();
            string msg; cin.ignore();
            cout << "  Announcement: "; getline(cin, msg);
            ofstream f("announcements.txt", ios::app);
            if (!f) throw runtime_error("Cannot post announcement.");
            f << "[" << subject << " Teacher | " << getCurrentTimestamp() << "] " << msg << endl;
            cout << "   Announcement posted!\n";
            printSeparator();
        } catch (exception& e) {
            cout << "   " << e.what() << endl;
        }
    }

    void uploadAssignment() {
        try {
            printSeparator();
            cout << "        UPLOAD ASSIGNMENT                \n";
            printSeparator();
            string title, desc, deadline;
            cin.ignore();
            cout << "  Assignment Title: "; getline(cin, title);
            cout << "  Description     : "; getline(cin, desc);
            cout << "  Deadline (DD/MM/YYYY): "; cin >> deadline;
            ofstream f(subject + "_assignments.txt", ios::app);
            if (!f) throw runtime_error("Cannot save assignment.");
            f << "Title: " << title << " | Desc: " << desc << " | Due: " << deadline << " | Posted: " << getCurrentTimestamp() << endl;
            cout << "   Assignment uploaded!\n";
            printSeparator();
        } catch (exception& e) {
            cout << "   " << e.what() << endl;
        }
    }

    void gradeStudent() {
        try {
            printSeparator();
            cout << "        GRADE STUDENT                   \n";
            printSeparator();
            string prn;
            cout << "  Student PRN : "; cin >> prn;
            float marks;
            cout << "  Marks (0-100): ";
            while (!(cin >> marks) || marks < 0 || marks > 100) {
                cin.clear(); cin.ignore(10000, '\n');
                cout << "   Invalid! Enter 0-100: ";
            }
            string remarks; cin.ignore();
            cout << "  Remarks     : "; getline(cin, remarks);
            ofstream f(subject + "_grades.txt", ios::app);
            if (!f) throw runtime_error("Cannot save grade.");
            f << prn << "," << marks << "," << remarks << "," << getCurrentTimestamp() << endl;
            cout << "   Grade saved for " << prn << "\n";
            printSeparator();
        } catch (exception& e) {
            cout << "   " << e.what() << endl;
        }
    }

    void individualReport() {
        try {
            printSeparator();
            cout << "        INDIVIDUAL STUDENT REPORT        \n";
            printSeparator();
            string prn;
            cout << "  Enter Student PRN: "; cin >> prn;

            // Show COA data for this student
            ifstream coa(subject + "_COA.txt");
            if (coa) {
                string line; bool found = false;
                cout << "\n   COA Responses:\n";
                while (getline(coa, line)) {
                    if (line.find(prn) != string::npos) { cout << "  " << line << "\n"; found = true; }
                }
                if (!found) cout << "  ℹ  No COA data for this student.\n";
            }
            // Show grades
            ifstream gf(subject + "_grades.txt");
            if (gf) {
                string line; bool found = false;
                cout << "\n   Grades:\n";
                while (getline(gf, line)) {
                    if (line.find(prn) != string::npos) { cout << "  " << line << "\n"; found = true; }
                }
                if (!found) cout << "  ℹ  No grades for this student.\n";
            }
            printSeparator();
        } catch (exception& e) {
            cout << "   " << e.what() << endl;
        }
    }

    void classAverage() {
        try {
            printSeparator();
            cout << "        CLASS AVERAGE PERFORMANCE        \n";
            printSeparator();
            ifstream f(subject + "_COA.txt");
            if (!f) { cout << "  ℹ  No COA data yet.\n"; printSeparator(); return; }
            string line; float total = 0; int count = 0;
            while (getline(f, line)) {
                size_t last = line.rfind(",");
                size_t prev = line.rfind(",", last - 1);
                if (last != string::npos && prev != string::npos) {
                    try {
                        // Format: name,prn,question,rating,date
                        // Find 4th comma for rating
                        int commas = 0; size_t pos = 0;
                        for (size_t i = 0; i < line.size(); i++) {
                            if (line[i] == ',') { commas++; if (commas == 3) { pos = i; break; } }
                        }
                        if (commas >= 3) {
                            size_t endpos = line.find(",", pos + 1);
                            string ratingStr = line.substr(pos + 1, endpos - pos - 1);
                            total += stof(ratingStr);
                            count++;
                        }
                    } catch (...) {}
                }
            }
            if (count == 0) cout << "  ℹ  No data to compute average.\n";
            else cout << "  Average COA Rating for " << subject << ": " << fixed << setprecision(2) << total / count << " / 10\n";
            printSeparator();
        } catch (exception& e) {
            cout << "   " << e.what() << endl;
        }
    }

    void broadcastMessage() {
        try {
            printSeparator();
            cout << "        BROADCAST MESSAGE               \n";
            printSeparator();
            string msg; cin.ignore();
            cout << "  Message: "; getline(cin, msg);
            ofstream f("announcements.txt", ios::app);
            if (!f) throw runtime_error("Cannot send broadcast.");
            f << "[BROADCAST | " << subject << " | " << getCurrentTimestamp() << "] " << msg << endl;
            cout << "   Broadcast sent to all students!\n";
            printSeparator();
        } catch (exception& e) {
            cout << "   " << e.what() << endl;
        }
    }

public:
    Teacher(string s) { subject = s; }

    void menu() {
        try {
            // Teacher login
            printSeparator();
            cout << "           TEACHER LOGIN                \n";
            printSeparator();
            cout << "  1. Login\n  2. Register\n  Choice: ";
            int opt; validateIntInput(opt, 1, 2);
            string tid, pwd;
            cout << "  Teacher ID : "; cin >> tid;
            cout << "  Password   : "; cin >> pwd;

            if (opt == 2) {
                if (registerUser(tid, pwd, "teacher"))
                    cout << "   Registered! Please login.\n";
                else { cout << "   ID already exists!\n"; return; }
                // Re-login
                cout << "\n--- LOGIN ---\n";
                cout << "  Teacher ID : "; cin >> tid;
                cout << "  Password   : "; cin >> pwd;
            }
            if (!loginUser(tid, pwd, "teacher")) {
                cout << "   Invalid credentials!\n"; return;
            }
            name = tid;
            logSession(tid + " [" + subject + "]", "Teacher");
            cout << "   Welcome, Teacher! Subject: " << subject << "\n";

            int sidx = 0;
            string sub5[5] = {"OOP", "DAA", "DBMS", "P&S", "CS"};
            for (int i = 0; i < 5; i++) if (sub5[i] == subject) sidx = i + 1;
            showObjectives(sidx);

            int c;
            do {
                printSeparator();
                cout << "           TEACHER MENU  [ " << subject << " ]\n";
                printSeparator();
                cout << "  1.    View Course Outcome Assessment\n";
                cout << "  2.    View Course Feedback Ratings\n";
                cout << "  3.     Give Suggestion to Student\n";
                cout << "  4.    Mark Student Attendance\n";
                cout << "  5.    Post Announcement\n";
                cout << "  6.    Upload Assignment\n";
                cout << "  7.    Grade Student\n";
                cout << "  8.    View Individual Student Report\n";
                cout << "  9.    View Class Average Performance\n";
                cout << "  10.   Broadcast Message to All Students\n";
                cout << "  11.   Logout\n";
                cout << "--------------------------------------------\n";
                cout << "  Choice: ";
                validateIntInput(c, 1, 11);

                if (c == 1) {
                    printSeparator();
                    cout << "       COURSE OUTCOME ASSESSMENT - " << subject << "\n";
                    printSeparator();
                    ifstream f(subject + "_COA.txt");
                    string l; bool empty = true;
                    while (getline(f, l)) { cout << "  " << l << endl; empty = false; }
                    if (empty) cout << "  ℹ  No data available yet.\n";
                    printSeparator();
                }
                if (c == 2) {
                    printSeparator();
                    cout << "       COURSE FEEDBACK - " << subject << "\n";
                    printSeparator();
                    ifstream f(subject + "_Feedback.txt");
                    string l; bool empty = true;
                    while (getline(f, l)) { cout << "  " << l << endl; empty = false; }
                    if (empty) cout << "  ℹ  No feedback available yet.\n";
                    printSeparator();
                }
                if (c == 3) {
                    printSeparator();
                    cout << "           GIVE SUGGESTION\n";
                    printSeparator();
                    string stu, msg;
                    cout << "  Student PRN : "; cin >> stu;
                    cin.ignore();
                    cout << "  Message     : "; getline(cin, msg);
                    ofstream f(stu + "_" + subject + "_Suggestion.txt", ios::app);
                    if (!f) throw runtime_error("Cannot write suggestion.");
                    f << "[Teacher | " << getCurrentTimestamp() << "] " << msg << endl;
                    cout << "   Suggestion sent!\n";
                    printSeparator();
                }
                if (c == 4)  markAttendance();
                if (c == 5)  postAnnouncement();
                if (c == 6)  uploadAssignment();
                if (c == 7)  gradeStudent();
                if (c == 8)  individualReport();
                if (c == 9)  classAverage();
                if (c == 10) broadcastMessage();
            } while (c != 11);

            cout << "   Teacher logged out.\n";
        } catch (exception& e) {
            cout << "   Unexpected error: " << e.what() << endl;
        }
    }
};

// ===================== ADMIN =====================
class Admin : public User {

    void viewStudents() {
        try {
            printSeparator();
            cout << "            STUDENT RECORDS              \n";
            printSeparator();
            ifstream f("students.txt");
            if (!f) throw runtime_error("No student records file found.");
            string l; bool empty = true;
            while (getline(f, l)) { cout << "  " << l << endl; empty = false; }
            if (empty) cout << "  ℹ  No student records found.\n";
            printSeparator();
        } catch (exception& e) {
            cout << "   " << e.what() << endl;
        }
    }

    void searchStudent() {
        try {
            printSeparator();
            cout << "         SEARCH STUDENT                  \n";
            printSeparator();
            cout << "  Enter PRN or Name: "; string key; cin >> key;
            ifstream f("students.txt");
            if (!f) throw runtime_error("No student file.");
            string line; bool found = false;
            bool inBlock = false; string block = "";
            while (getline(f, line)) {
                if (line.find("---") != string::npos) {
                    if (inBlock && block.find(key) != string::npos) { cout << block; found = true; }
                    inBlock = true; block = line + "\n";
                } else {
                    block += line + "\n";
                }
            }
            if (inBlock && block.find(key) != string::npos) { cout << block; found = true; }
            if (!found) cout << "  ℹ  No student found with: " << key << "\n";
            printSeparator();
        } catch (exception& e) {
            cout << "   " << e.what() << endl;
        }
    }

    void removeStudent() {
        try {
            printSeparator();
            cout << "         REMOVE STUDENT                  \n";
            printSeparator();
            string prn; cout << "  PRN to remove: "; cin >> prn;
            // Remove from students.txt
            ifstream fin("students.txt");
            if (!fin) { cout << "  ℹ  No student records.\n"; return; }
            vector<string> lines; string line;
            bool skip = false;
            while (getline(fin, line)) {
                if (line.find("PRN     : " + prn) != string::npos) skip = true;
                if (!skip) lines.push_back(line);
                if (skip && line.find("----") != string::npos && line.length() > 5) {
                    // skip block until end separator
                }
                if (skip && line == "--------------------------------------------") skip = false;
            }
            fin.close();
            ofstream fout("students.txt");
            for (auto& l : lines) fout << l << "\n";
            // Remove from auth
            ifstream ain("student_auth.txt");
            vector<string> authLines;
            while (getline(ain, line)) {
                if (line.find(prn + ",") != 0) authLines.push_back(line);
            }
            ain.close();
            ofstream aout("student_auth.txt");
            for (auto& l : authLines) aout << l << "\n";
            cout << "   Student " << prn << " removed.\n";
            printSeparator();
        } catch (exception& e) {
            cout << "   " << e.what() << endl;
        }
    }

    void resetPassword() {
        try {
            printSeparator();
            cout << "         RESET USER PASSWORD             \n";
            printSeparator();
            cout << "  Role (student/teacher): "; string role; cin >> role;
            cout << "  User ID/PRN: "; string uid; cin >> uid;
            string newPwd = "pass123";
            string filename = role + "_auth.txt";
            ifstream fin(filename);
            if (!fin) throw runtime_error("Auth file not found for role: " + role);
            vector<string> lines; string line; bool found = false;
            while (getline(fin, line)) {
                if (line.find(uid + ",") == 0) {
                    lines.push_back(uid + "," + xorEncrypt(newPwd));
                    found = true;
                } else lines.push_back(line);
            }
            fin.close();
            if (!found) { cout << "   User not found.\n"; return; }
            ofstream fout(filename);
            for (auto& l : lines) fout << l << "\n";
            cout << "   Password reset to: pass123\n";
            printSeparator();
        } catch (exception& e) {
            cout << "   " << e.what() << endl;
        }
    }

    void manageTimetable() {
        try {
            printSeparator();
            cout << "         MANAGE EXAM TIMETABLE           \n";
            printSeparator();
            cout << "  1. View Timetable\n  2. Add Exam Entry\n  3. Clear Timetable\n";
            cout << "  Choice: ";
            int c; validateIntInput(c, 1, 3);
            if (c == 1) {
                ifstream f("timetable.txt");
                if (!f) { cout << "  ℹ  No timetable yet.\n"; return; }
                string line; while (getline(f, line)) cout << "  " << line << "\n";
            } else if (c == 2) {
                string sub, date, time;
                cin.ignore();
                cout << "  Subject: "; getline(cin, sub);
                cout << "  Date   : "; cin >> date;
                cout << "  Time   : "; cin >> time;
                ofstream f("timetable.txt", ios::app);
                if (!f) throw runtime_error("Cannot write timetable.");
                f << sub << " | " << date << " | " << time << endl;
                cout << "   Exam entry added!\n";
            } else {
                ofstream f("timetable.txt", ofstream::trunc);
                cout << "   Timetable cleared.\n";
            }
            printSeparator();
        } catch (exception& e) {
            cout << "   " << e.what() << endl;
        }
    }

    void postAnnouncement() {
        try {
            printSeparator();
            cout << "        POST COLLEGE ANNOUNCEMENT        \n";
            printSeparator();
            string msg; cin.ignore();
            cout << "  Announcement: "; getline(cin, msg);
            ofstream f("announcements.txt", ios::app);
            if (!f) throw runtime_error("Cannot post announcement.");
            f << "[ADMIN | " << getCurrentTimestamp() << "] " << msg << endl;
            cout << "   Announcement posted!\n";
            printSeparator();
        } catch (exception& e) {
            cout << "   " << e.what() << endl;
        }
    }

    void viewComplaints() {
        try {
            printSeparator();
            cout << "        STUDENT COMPLAINTS               \n";
            printSeparator();
            ifstream f("complaints.txt");
            if (!f) { cout << "  ℹ  No complaints filed.\n"; printSeparator(); return; }
            string line; bool found = false;
            while (getline(f, line)) { cout << "  " << line << "\n"; found = true; }
            if (!found) cout << "  ℹ  No complaints yet.\n";
            printSeparator();
        } catch (exception& e) {
            cout << "   " << e.what() << endl;
        }
    }

    void viewTopStudents() {
        try {
            printSeparator();
            cout << "        TOP PERFORMING STUDENTS          \n";
            printSeparator();
            // Read points from all student files
            ifstream sf("students.txt");
            if (!sf) { cout << "  ℹ  No students.\n"; return; }
            vector<pair<int, string>> leaderboard;
            string line, curPRN = "", curName = "";
            while (getline(sf, line)) {
                if (line.find("PRN     : ") != string::npos) curPRN = line.substr(10);
                if (line.find("Name    : ") != string::npos) curName = line.substr(10);
                if (line.find("---") != string::npos && !curPRN.empty()) {
                    // Trim whitespace
                    while (!curPRN.empty() && curPRN.back() == ' ') curPRN.pop_back();
                    ifstream pf(curPRN + "_points.txt");
                    int pts = 0; if (pf) pf >> pts;
                    if (!curName.empty())
                        leaderboard.push_back({pts, curName + " [" + curPRN + "]"});
                    curPRN = ""; curName = "";
                }
            }
            sort(leaderboard.rbegin(), leaderboard.rend());
            int rank = 1;
            for (auto& p : leaderboard) {
                cout << "  " << rank++ << ". " << p.second << " - " << p.first << " pts\n";
            }
            if (leaderboard.empty()) cout << "  ℹ  No data yet.\n";
            printSeparator();
        } catch (exception& e) {
            cout << "   " << e.what() << endl;
        }
    }

    void viewHighStressStudents() {
        try {
            printSeparator();
            cout << "         HIGH STRESS STUDENTS             \n";
            printSeparator();
            ifstream f("wellness.txt");
            if (!f) { cout << "  ℹ  No wellness data.\n"; printSeparator(); return; }
            string line; bool found = false;
            while (getline(f, line)) {
                // Format: name,prn,score,date
                size_t p1 = line.find(",");
                size_t p2 = line.find(",", p1 + 1);
                size_t p3 = line.find(",", p2 + 1);
                if (p1 != string::npos && p2 != string::npos) {
                    int score = stoi(line.substr(p2 + 1, p3 - p2 - 1));
                    if (score <= 10) { cout << "    " << line << "\n"; found = true; }
                }
            }
            if (!found) cout << "   No high-stress students found.\n";
            printSeparator();
        } catch (exception& e) {
            cout << "   " << e.what() << endl;
        }
    }

    void viewSessionLog() {
        try {
            printSeparator();
            cout << "        SESSION LOG                      \n";
            printSeparator();
            ifstream f("session_log.txt");
            if (!f) { cout << "  ℹ  No session log found.\n"; printSeparator(); return; }
            string line; bool found = false;
            while (getline(f, line)) { cout << "  " << line << "\n"; found = true; }
            if (!found) cout << "  ℹ  Session log is empty.\n";
            printSeparator();
        } catch (exception& e) {
            cout << "   " << e.what() << endl;
        }
    }

    void backupData() {
        try {
            printSeparator();
            cout << "        BACKUP DATA                      \n";
            printSeparator();
            vector<string> files = {"students.txt", "wellness.txt", "booking.txt",
                                    "announcements.txt", "timetable.txt", "complaints.txt",
                                    "session_log.txt", "peer_forum.txt"};
            ofstream backup("backup_" + getCurrentDate().substr(0,2) + ".txt");
            if (!backup) throw runtime_error("Cannot create backup file.");
            backup << "=== BACKUP: " << getCurrentTimestamp() << " ===\n\n";
            for (auto& fn : files) {
                ifstream f(fn);
                if (f) {
                    backup << "\n--- " << fn << " ---\n";
                    string line;
                    while (getline(f, line)) backup << line << "\n";
                }
            }
            cout << "   Backup created successfully!\n";
            printSeparator();
        } catch (exception& e) {
            cout << "   " << e.what() << endl;
        }
    }

    void subjectReports() {
        try {
            printSeparator();
            cout << "  Select Subject:\n";
            cout << "  1. OOP  2. DAA  3. DBMS  4. P&S  5. CS\n";
            printSeparator();
            cout << "  Choice: ";
            int s; validateIntInput(s, 1, 5);
            string sub[5] = {"OOP", "DAA", "DBMS", "P&S", "CS"};

            showObjectives(s);

            printSeparator();
            cout << "       COURSE OUTCOME ASSESSMENT - " << sub[s - 1] << "\n";
            printSeparator();
            ifstream fcoa(sub[s - 1] + "_COA.txt");
            string l; bool emptyC = true;
            while (getline(fcoa, l)) { cout << "  " << l << endl; emptyC = false; }
            if (emptyC) cout << "  ℹ  No COA data available yet.\n";

            printSeparator();
            cout << "       COURSE FEEDBACK - " << sub[s - 1] << "\n";
            printSeparator();
            ifstream ffb(sub[s - 1] + "_Feedback.txt");
            bool emptyF = true;
            while (getline(ffb, l)) { cout << "  " << l << endl; emptyF = false; }
            if (emptyF) cout << "  ℹ  No feedback data available yet.\n";
            printSeparator();
        } catch (exception& e) {
            cout << "   " << e.what() << endl;
        }
    }

public:
    void menu() {
        try {
            // Admin login
            printSeparator();
            cout << "              ADMIN LOGIN                \n";
            printSeparator();
            string aid, pwd;
            cout << "  Admin ID : "; cin >> aid;
            cout << "  Password : "; cin >> pwd;

            // Default admin: admin/admin123
            if (!(aid == "admin" && pwd == "admin123")) {
                if (!loginUser(aid, pwd, "admin")) {
                    cout << "   Invalid admin credentials!\n"; return;
                }
            }
            logSession(aid, "Admin");
            cout << "   Welcome, Admin!\n";

            int c;
            do {
                printSeparator();
                cout << "              ADMIN MENU                \n";
                printSeparator();
                cout << "  --- STUDENTS ---\n";
                cout << "  1.    View All Students\n";
                cout << "  2.    Search Student\n";
                cout << "  3.    Remove Student\n";
                cout << "  4.    Reset User Password\n";
                cout << "  --- REPORTS ---\n";
                cout << "  5.    View Wellness Data\n";
                cout << "  6.    View Booking Records\n";
                cout << "  7.    View Subject Reports\n";
                cout << "  8.     View High Stress Students\n";
                cout << "  9.    View Top Performing Students\n";
                cout << "  10.   View Student Complaints\n";
                cout << "  --- MANAGEMENT ---\n";
                cout << "  11.   Manage Exam Timetable\n";
                cout << "  12.   Post Announcement\n";
                cout << "  13.   View Session Log\n";
                cout << "  14.   Backup All Data\n";
                cout << "  15.   Logout\n";
                cout << "--------------------------------------------\n";
                cout << "  Choice: ";
                validateIntInput(c, 1, 15);

                if (c == 1)  viewStudents();
                if (c == 2)  searchStudent();
                if (c == 3)  removeStudent();
                if (c == 4)  resetPassword();
                if (c == 5) {
                    printSeparator();
                    cout << "          WELLNESS CHECK-IN DATA\n";
                    printSeparator();
                    ifstream f("wellness.txt");
                    string l; bool empty = true;
                    while (getline(f, l)) { cout << "  " << l << endl; empty = false; }
                    if (empty) cout << "  ℹ  No wellness data found.\n";
                    printSeparator();
                }
                if (c == 6) {
                    printSeparator();
                    cout << "          COUNSELLOR BOOKING RECORDS\n";
                    printSeparator();
                    ifstream f("booking.txt");
                    string l; bool empty = true;
                    while (getline(f, l)) { cout << "  " << l << endl; empty = false; }
                    if (empty) cout << "  ℹ  No bookings found.\n";
                    printSeparator();
                }
                if (c == 7)  subjectReports();
                if (c == 8)  viewHighStressStudents();
                if (c == 9)  viewTopStudents();
                if (c == 10) viewComplaints();
                if (c == 11) manageTimetable();
                if (c == 12) postAnnouncement();
                if (c == 13) viewSessionLog();
                if (c == 14) backupData();
            } while (c != 15);

            cout << "   Admin logged out.\n";
        } catch (exception& e) {
            cout << "   Unexpected error: " << e.what() << endl;
        }
    }
};

// ===================== MAIN =====================
int main() {
    try {
        cout << "\n";
        printSeparator();
        cout << "    SMART ACADEMIC & MENTAL HEALTH SYSTEM\n";
        cout << "  Version 2.0  |  " << getCurrentTimestamp() << "\n";
        printSeparator();

        int t;
        cout << "\n  1.   Student\n";
        cout << "  2.   Teacher\n";
        cout << "  3.    Admin\n";
        cout << "--------------------------------------------\n";
        cout << "  Login as: ";
        validateIntInput(t, 1, 3);
        cin.ignore();

        User* u = nullptr;

        if (t == 1) {
            u = new Student();
        } else if (t == 2) {
            printSeparator();
            cout << "  Select Your Subject:\n";
            cout << "  1. OOP  2. DAA  3. DBMS  4. P&S  5. CS\n";
            printSeparator();
            cout << "  Choice: ";
            int s; validateIntInput(s, 1, 5);
            string sub[5] = {"OOP", "DAA", "DBMS", "P&S", "CS"};
            u = new Teacher(sub[s - 1]);
        } else {
            u = new Admin();
        }

        u->menu();
        delete u;

        printSeparator();
        cout << "     Thank you for using the system!\n";
        printSeparator();
    } catch (exception& e) {
        cout << "\n   Fatal Error: " << e.what() << endl;
        return 1;
    } catch (...) {
        cout << "\n   Unknown fatal error occurred.\n";
        return 1;
    }
    return 0;
}