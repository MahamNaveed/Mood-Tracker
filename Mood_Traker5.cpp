#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <stack>
#include <map>
#include <ctime>
#include <fstream>
#include <cmath>
#include <algorithm>
#include <sstream> // For string parsing
#include <cstdlib> // For rand()

using namespace std;

// ==========================================
// 1. HELPER FUNCTIONS2
// ==========================================

// Simple Encryption (XOR Cipher)
string encryptDecrypt(string input) {
    char key = 'K'; 
    string output = input;
    for (int i = 0; i < input.size(); i++)
        output[i] = input[i] ^ key;
    return output;
}

string getCurrentDate() {
    time_t now = time(0);
    char* dt = ctime(&now);
    string date(dt);
    return date.substr(0, date.length() - 1);
}

// Helper to convert string to lowercase for smart matching
string toLower(string s) {
    string res = s;
    transform(res.begin(), res.end(), res.begin(), ::tolower);
    return res;
}

// [UPDATED FEATURE]: Smart AI Suggestions (Covers almost all moods)
string getSuggestion(string moodInput) {
    string m = toLower(moodInput);
    srand(time(0)); // Seed random

    // 1. SAD / DEPRESSED / LOW
    if (m.find("sad") != string::npos || m.find("depress") != string::npos || m.find("cry") != string::npos || 
        m.find("low") != string::npos || m.find("upset") != string::npos || m.find("bad") != string::npos || m.find("lonely") != string::npos) {
        
        string opts[] = {
            "Take a gentle walk outside to get fresh air.",
            "Call or text a friend you trust.",
            "Watch your favorite comfort movie.",
            "Listen to calm, soothing music (lo-fi beats).",
            "Cry if you need to; it releases stress hormones.",
            "Wrap yourself in a warm blanket and drink tea.",
            "Write down your feelings in a journal.",
            "Avoid social media for a few hours."
        };
        return opts[rand() % 8];
    }

    // 2. HAPPY / EXCITED / GOOD
    else if (m.find("happy") != string::npos || m.find("good") != string::npos || m.find("great") != string::npos || 
             m.find("excit") != string::npos || m.find("joy") != string::npos || m.find("awesome") != string::npos) {
        
        string opts[] = {
            "Share your happiness with someone!",
            "Write down exactly why you are happy to remember this later.",
            "Treat yourself to a nice meal.",
            "Use this energy to finish a pending task.",
            "Do a little dance!",
            "Plan something fun for the weekend.",
            "Take a selfie to capture the moment."
        };
        return opts[rand() % 7];
    }

    // 3. ANGRY / FRUSTRATED / MAD
    else if (m.find("angry") != string::npos || m.find("mad") != string::npos || m.find("frustrat") != string::npos || 
             m.find("irritat") != string::npos || m.find("hate") != string::npos || m.find("furious") != string::npos) {
        
        string opts[] = {
            "Take 10 deep breaths (4 seconds in, 4 seconds out).",
            "Step away from the situation immediately.",
            "Write an angry letter, then tear it up (don't send it).",
            "Do some intense exercise (pushups or running).",
            "Listen to loud music to vent energy.",
            "Splash cold water on your face.",
            "Count backwards from 100."
        };
        return opts[rand() % 7];
    }

    // 4. ANXIOUS / NERVOUS / STRESSED
    else if (m.find("anxious") != string::npos || m.find("nervous") != string::npos || m.find("stress") != string::npos || 
             m.find("worr") != string::npos || m.find("panic") != string::npos || m.find("scared") != string::npos) {
        
        string opts[] = {
            "Try the 5-4-3-2-1 grounding technique.",
            "Drink a glass of water slowly.",
            "Focus on one small thing you can control right now.",
            "Listen to 'Brown Noise' or 'Rain Sounds'.",
            "Declutter your desk or room for 5 minutes.",
            "Write down your worries list.",
            "Stretch your neck and shoulders."
        };
        return opts[rand() % 7];
    }

    // 5. TIRED / LAZY / EXHAUSTED
    else if (m.find("tired") != string::npos || m.find("lazy") != string::npos || m.find("sleep") != string::npos || 
             m.find("exhaust") != string::npos || m.find("drain") != string::npos || m.find("fatigue") != string::npos) {
        
        string opts[] = {
            "Take a 20-minute power nap (set an alarm!).",
            "Drink a large glass of water, you might be dehydrated.",
            "Step outside for natural light.",
            "Do the '5 Minute Rule' - just work for 5 mins then stop.",
            "Turn off screens and rest your eyes.",
            "Wash your face with cold water."
        };
        return opts[rand() % 6];
    }

    // 6. BORED
    else if (m.find("bored") != string::npos || m.find("nothing") != string::npos || m.find("dull") != string::npos) {
        
        string opts[] = {
            "Read that book you bought but never started.",
            "Learn a random fact on Wikipedia.",
            "Rearrange your room furniture.",
            "Try a new recipe or cook something.",
            "Draw or doodle something random.",
            "Call an old friend."
        };
        return opts[rand() % 6];
    }

    // 7. DEFAULT / UNKNOWN (For any other random mood)
    else {
        string opts[] = {
            "Take a moment to breathe and reflect.",
            "Drink some water and stretch.",
            "Be kind to yourself today.",
            "Write down one goal for today.",
            "Whatever you are feeling, it is valid."
        };
        return opts[rand() % 5];
    }
}

// ==========================================
// 2. DATA STRUCTURE: DOUBLY LINKED LIST (Mood History)
// ==========================================
struct MoodNode {
    string date;
    string mood;
    string reason;
    string futureNote; 
    MoodNode* next;
    MoodNode* prev;

    MoodNode(string d, string m, string r, string f = "N/A") 
        : date(d), mood(m), reason(r), futureNote(f), next(NULL), prev(NULL) {}
};

class MoodHistory {
public:
    MoodNode* head;
    MoodNode* tail;

    MoodHistory() { head = tail = NULL; }

    void addMood(string mood, string reason, string dateOverride = "") {
        string d = (dateOverride == "") ? getCurrentDate() : dateOverride;
        MoodNode* newNode = new MoodNode(d, mood, reason);
        if (!head) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
    }

    // [FRIEND'S FEATURE]: Add Future Note to existing mood
    bool addFutureNoteToDate(string searchDate, string note) {
        MoodNode* temp = tail; // Search from latest
        while (temp) {
            if (temp->date.find(searchDate) != string::npos) {
                temp->futureNote = note;
                return true;
            }
            temp = temp->prev;
        }
        return false;
    }

    // [FRIEND'S FEATURE]: Search functionality
    void searchByDate(string searchDate) {
        MoodNode* temp = tail;
        bool found = false;
        while (temp) {
            if (temp->date.find(searchDate) != string::npos) {
                cout << "\n--- Entry Found ---\n";
                cout << "Date: " << temp->date << endl;
                cout << "Mood: " << temp->mood << endl;
                cout << "Reason: " << temp->reason << endl;
                cout << "Future Note: " << temp->futureNote << endl;
                found = true;
            }
            temp = temp->prev;
        }
        if (!found) cout << "No entry found for date: " << searchDate << endl;
    }

    // [FRIEND'S FEATURE]: Delete Last Entry (for Undo logic)
    MoodNode deleteLast() {
        if (!tail) return MoodNode("", "", ""); 
        
        MoodNode* temp = tail;
        MoodNode deletedData = *temp; // Copy data to return
        
        if (head == tail) {
            head = tail = NULL;
        } else {
            tail = tail->prev;
            tail->next = NULL;
        }
        delete temp;
        return deletedData;
    }

    // [FRIEND'S FEATURE]: Restore deleted node (Undo logic)
    void restoreNode(MoodNode node) {
        MoodNode* newNode = new MoodNode(node.date, node.mood, node.reason, node.futureNote);
        if (!head) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
    }

    void displayHistory() {
        if (!head) {
            cout << "No mood history found.\n";
            return;
        }
        MoodNode* temp = tail; 
        cout << "\n--- Mood History (Latest First) ---\n";
        while (temp) {
            cout << "Date: " << temp->date << " | Mood: " << temp->mood << endl;
            cout << "Reason: " << temp->reason << endl;
            cout << "Future Note: " << temp->futureNote << endl; 
            cout << "-----------------------------------\n";
            temp = temp->prev;
        }
    }
    
    // Helper to get only the LATEST mood for the report (current session)
    MoodNode* getLastMood() {
        return tail;
    }
};

// ==========================================
// 3. DATA STRUCTURE: MIN-HEAP (Task Manager)
// ==========================================
struct Task {
    int id;
    string desc;
    int priority; 

    bool operator>(const Task& other) const {
        return priority > other.priority;
    }
};

class TaskManager {
    priority_queue<Task, vector<Task>, greater<Task> > taskQueue; 
    int taskCounter;

public:
    TaskManager() { taskCounter = 1; }

    void addTask(string desc, int prio) {
        Task t = {taskCounter++, desc, prio};
        taskQueue.push(t);
        cout << "Task added successfully!\n";
    }

    bool viewTopTask() {
        if (taskQueue.empty()) {
            cout << "No pending tasks.\n";
            return false;
        }
        Task t = taskQueue.top();
        cout << "\n>>> HIGHEST PRIORITY TASK <<<\n";
        cout << "ID: " << t.id << " | Priority: " << t.priority << " | Task: " << t.desc << endl;
        return true;
    }

    void completeTask() {
        if (taskQueue.empty()) return;
        cout << "Completed task: " << taskQueue.top().desc << endl;
        taskQueue.pop();
    }
    
    int getPendingCount() { return taskQueue.size(); }

    vector<Task> getTasksForReport() {
        vector<Task> reportList;
        priority_queue<Task, vector<Task>, greater<Task> > tempQueue = taskQueue;
        
        while(!tempQueue.empty()) {
            reportList.push_back(tempQueue.top());
            tempQueue.pop();
        }
        return reportList;
    }
};

// ==========================================
// 4. DATA STRUCTURE: BINARY SEARCH TREE (User Management)
// ==========================================
struct UserNode {
    string username;
    string password; 
    string email;
    string dateRegistered; 
    MoodHistory moodHistory;
    TaskManager taskManager;
    UserNode* left;
    UserNode* right;

    UserNode(string u, string p, string e, string d) : username(u), email(e), dateRegistered(d), left(NULL), right(NULL) {
        password = encryptDecrypt(p); 
    }
};

class UserBST {
    UserNode* root;

    UserNode* insertRec(UserNode* node, string u, string p, string e, string d) {
        if (!node) return new UserNode(u, p, e, d);
        if (u < node->username)
            node->left = insertRec(node->left, u, p, e, d);
        else if (u > node->username)
            node->right = insertRec(node->right, u, p, e, d);
        return node;
    }

    UserNode* searchRec(UserNode* node, string u) {
        if (!node || node->username == u) return node;
        if (u < node->username) return searchRec(node->left, u);
        return searchRec(node->right, u);
    }

public:
    UserBST() { root = NULL; }

    void registerUser(string u, string p, string e, string d) {
        if (searchUser(u) != NULL) {
            return; 
        }
        root = insertRec(root, u, p, e, d);
    }

    UserNode* searchUser(string u) {
        return searchRec(root, u);
    }
};

// ==========================================
// 5. DATA STRUCTURE: HASH TABLE (Auth System)
// ==========================================
const int TABLE_SIZE = 10;

class AuthHashTable {
    struct AuthEntry {
        string username;
        string password;
    };
    vector<AuthEntry> table[TABLE_SIZE];

    int hashFunction(string key) {
        int sum = 0;
        for (char c : key) sum += c;
        return sum % TABLE_SIZE;
    }

public:
    void addCredential(string u, string p) {
        int idx = hashFunction(u);
        table[idx].push_back({u, encryptDecrypt(p)});
    }

    bool authenticate(string u, string p) {
        int idx = hashFunction(u);
        string encPass = encryptDecrypt(p);
        for (auto& entry : table[idx]) {
            if (entry.username == u && entry.password == encPass) {
                return true;
            }
        }
        return false;
    }
};

// ==========================================
// 6. ADVANCED FEATURES: PREDICTION & REPORTS
// ==========================================
class AdvancedFeatures {
public:
    void predictMood(MoodHistory& history) {
        if (!history.head) {
            cout << "No data for prediction.\n";
            return;
        }
        string lastMood = history.tail->mood;
        cout << "\n[AI Prediction]: Based on your recent '" << lastMood << "' state...\n";
        if(lastMood.find("Happy") != string::npos || lastMood.find("happy") != string::npos) 
            cout << "Prediction: High productivity expected today!\n";
        else 
            cout << "Prediction: Take it easy. Focus on self-care today.\n";
    }

    // =========================================================
    // UPDATED REPORT GENERATION (APPEND MODE - CUMULATIVE)
    // =========================================================
    void generateReport(UserNode* user) {
        string filename = user->username + "_Report.txt";
        
        // FIX: Opened in 'ios::app' mode so it adds to file instead of deleting it
        ofstream file(filename.c_str(), ios::app); 
        
        file << "\n=================================\n";
        file << "      MINDWELL WEEKLY REPORT      \n";
        file << "=================================\n\n";
        
        file << "User: " << user->username << "\n";
        file << "Email: " << user->email << "\n";
        file << "Date Generated: " << getCurrentDate() << "\n\n";
        
        // Only write the current status to the report, 
        // effectively creating a log entry in the file.
        
        file << "--- Mood Status (Current) ---\n";
        MoodNode* latest = user->moodHistory.getLastMood();
        if (latest) {
            file << "Mood: " << latest->mood << "\n";
            file << "Reason: " << latest->reason << "\n";
            file << "Future Note: " << latest->futureNote << "\n";
        } else {
            file << "No active mood logged this session.\n";
        }

        file << "\n--- Pending Tasks ---\n";
        int count = user->taskManager.getPendingCount();
        file << "Total Pending: " << count << "\n";
        
        if (count > 0) {
            vector<Task> tasks = user->taskManager.getTasksForReport();
            for (int i = 0; i < tasks.size(); i++) {
                file << "Priority-" << tasks[i].priority << ": " << tasks[i].desc << "\n";
            }
        }

        file << "\n--- Mood Insights ---\n";
        file << "Report generated successfully using File Handling.\n";
        file << "------------------------------------------\n"; // Separator for next entry
        
        file.close();
        cout << "\n[Success] Report updated in: " << filename << "\n";
    }
};

// ==========================================
// 7. MAIN SYSTEM CONTROLLER
// ==========================================
class MindWellApp {
    UserBST userTree;
    AuthHashTable auth;
    AdvancedFeatures features;
    UserNode* currentUser;
    
    stack<MoodNode> undoStack; 

    // File to store all users
    const string USER_FILE = "MindWell_Users.txt"; 
    // NEW: File to store all mood history persistently
    const string MOOD_FILE = "MindWell_MoodHistory.txt";

    int totalUsersRegistered;

public:
    MindWellApp() : currentUser(NULL), totalUsersRegistered(0) {
        loadUsersFromFile();
    }

    void loadUsersFromFile() {
        ifstream file(USER_FILE.c_str());
        if (!file.is_open()) return; 

        string line, u, p, e, d;
        while (getline(file, line)) {
            if (line.find("User: ") != string::npos) {
                u = line.substr(6); 
                getline(file, line); 
                p = line.substr(10); 
                getline(file, line); 
                e = line.substr(7);  
                getline(file, line); 
                d = line.substr(16); 

                userTree.registerUser(u, p, e, d);
                auth.addCredential(u, p);
                totalUsersRegistered++;
            }
        }
        file.close();
    }

    void saveUserToFile(string u, string p, string e, string d) {
        ofstream file(USER_FILE.c_str(), ios::app); 
        
        totalUsersRegistered++;
        file << "\n\tUser-" << totalUsersRegistered << "\n";
        file << "User: " << u << "\n";
        file << "password: " << p << "\n"; 
        file << "Email: " << e << "\n";
        file << "Date Generated: " << d << "\n\n";
        
        file.close();
    }

    // NEW: Save Mood to Global History File (Persistence)
    void saveMoodToHistoryFile(string u, string m, string r, string d) {
        ofstream file(MOOD_FILE.c_str(), ios::app);
        // Format: User|Date|Mood|Reason
        file << u << "|" << d << "|" << m << "|" << r << "\n";
        file.close();
    }

    // NEW: Load Moods for Specific User (Persistence)
    void loadMoodsForUser(string username) {
        ifstream file(MOOD_FILE.c_str());
        if (!file.is_open()) return;

        string line;
        while(getline(file, line)) {
            // Very simple parsing based on '|' delimiter
            stringstream ss(line);
            string u, d, m, r;
            getline(ss, u, '|');
            getline(ss, d, '|');
            getline(ss, m, '|');
            getline(ss, r, '|');

            if (u == username) {
                // Add to current user's linked list (History)
                currentUser->moodHistory.addMood(m, r, d);
            }
        }
        file.close();
    }

    void login() {
        string u, p;
        cout << "Enter Username: "; getline(cin, u);
        cout << "Enter Password: "; getline(cin, p);

        if (auth.authenticate(u, p)) {
            currentUser = userTree.searchUser(u);
            
            // [FIX]: Load previous history from file so Option 2 shows everything
            cout << "Loading your history...\n";
            loadMoodsForUser(u);
            
            cout << "Login Successful! Welcome " << u << ".\n";
            dashboard();
        } else {
            cout << "Invalid Credentials or User not registered!\n";
        }
    }

    void registerUser() {
        string u, p, e;
        cout << "Enter Username: "; getline(cin, u); 
        if(userTree.searchUser(u) != NULL) {
            cout << "Error: User already exists! Please Login.\n";
            return;
        }

        cout << "Enter Password: "; getline(cin, p); 
        cout << "Enter Email: "; cin >> e; 
        
        string date = getCurrentDate();

        userTree.registerUser(u, p, e, date);
        auth.addCredential(u, p);
        saveUserToFile(u, p, e, date);

        cout << "Registration Successful! Data saved to " << USER_FILE << ".\n";
    }

    void dashboard() {
        int choice;
        while (true) {
            cout << "\n=================================\n";
            cout << "       USER DASHBOARD (" << currentUser->username << ")\n";
            cout << "=================================\n";
            cout << "1. Log Mood (Get Suggestions)\n"; 
            cout << "2. View Mood History (All Time)\n"; // Updated Label
            cout << "3. Add Task\n";
            cout << "4. View/Complete Priority Task\n";
            cout << "5. AI Mood Prediction\n";
            cout << "6. Generate Report (File)\n";
            cout << "7. Add Future Note to Mood\n"; 
            cout << "8. Delete Last Mood (Push to Undo)\n"; 
            cout << "9. Undo Delete\n"; 
            cout << "10. Search Mood by Date\n"; 
            cout << "11. Logout\n";
            cout << "Choice: ";
            
            if (!(cin >> choice)) { 
                cout << "Invalid input!\n"; cin.clear(); cin.ignore(10000, '\n'); continue;
            }
            cin.ignore(); 

            switch (choice) {
                case 1: {
                    string m, r;
                    cout << "How are you feeling today? (e.g., Happy, Anxious, Bored...): "; 
                    getline(cin, m); 
                    cout << "Reason: "; getline(cin, r);
                    
                    string ans;
                    cout << "Would you like a suggestion? (yes/no): ";
                    getline(cin, ans);
                    if(ans == "yes" || ans == "Yes") {
                        cout << "\n>> Suggestion for '" << m << "': " << getSuggestion(m) << endl;
                    }

                    currentUser->moodHistory.addMood(m, r);
                    
                    // [FIX]: Save to global file immediately for persistence
                    saveMoodToHistoryFile(currentUser->username, m, r, getCurrentDate());
                    
                    break;
                }
                case 2:
                    currentUser->moodHistory.displayHistory();
                    break;
                case 3: {
                    string d; int p;
                    cout << "Task Description: "; getline(cin, d);
                    cout << "Priority (1-Highest, 10-Lowest): "; cin >> p;
                    currentUser->taskManager.addTask(d, p);
                    break;
                }
                case 4: {
                    bool hasTask = currentUser->taskManager.viewTopTask();
                    if (hasTask) {
                        char c; cout << "Complete this task? (y/n): "; cin >> c;
                        if(c == 'y' || c == 'Y') currentUser->taskManager.completeTask();
                    }
                    break;
                }
                case 5:
                    features.predictMood(currentUser->moodHistory);
                    break;
                case 6:
                    features.generateReport(currentUser);
                    break;
                case 7: { 
                    string dateSearch, note;
                    cout << "Enter a part of the date (e.g., 'Dec 31') to search: ";
                    getline(cin, dateSearch);
                    cout << "Enter Future Note: ";
                    getline(cin, note);
                    if(currentUser->moodHistory.addFutureNoteToDate(dateSearch, note)) {
                        cout << "Note added successfully!\n";
                    } else {
                        cout << "Date not found.\n";
                    }
                    break;
                }
                case 8: { 
                     MoodNode deleted = currentUser->moodHistory.deleteLast();
                     if(deleted.date != "") {
                        undoStack.push(deleted);
                        cout << "Last mood deleted. You can Undo this.\n";
                     } else {
                        cout << "History is empty.\n";
                     }
                     break;
                }
                case 9: { 
                    if(!undoStack.empty()) {
                        MoodNode m = undoStack.top();
                        undoStack.pop();
                        currentUser->moodHistory.restoreNode(m);
                        cout << "Undo successful! Mood restored.\n";
                    } else {
                        cout << "Nothing to Undo.\n";
                    }
                    break;
                }
                case 10: { 
                    string d;
                    cout << "Enter date to search: ";
                    getline(cin, d);
                    currentUser->moodHistory.searchByDate(d);
                    break;
                }
                case 11:
                    currentUser = NULL;
                    return;
                default: cout << "Invalid choice.\n";
            }
        }
    }

    void run() {
        int choice;
        while (true) {
            cout << "\n=================================\n";
            cout << "      MINDWELL - MAIN MENU       \n";
            cout << "=================================\n";
            cout << "1. Login (Load from File)\n";
            cout << "2. Register (Save to File)\n";
            cout << "3. Exit (Give Feedback)\n";
            cout << "Choice: ";
            
            if (!(cin >> choice)) {
                cout << "Invalid input!\n"; cin.clear(); cin.ignore(10000, '\n'); continue;
            }
            cin.ignore(); 

            switch (choice) {
                case 1: login(); break;
                case 2: registerUser(); break;
                case 3: {
                    string fb, msg;
                    cout << "Do you want to give feedback? (yes/no): ";
                    getline(cin, fb);
                    if(fb == "yes" || fb == "Yes") {
                        cout << "Enter Feedback: "; getline(cin, msg);
                        cout << "Thank you for your feedback!\n";
                    }
                    exit(0);
                }
                default: cout << "Invalid choice.\n";
            }
        }
    }
};

int main() {
    MindWellApp app;
    app.run();
    return 0;
}