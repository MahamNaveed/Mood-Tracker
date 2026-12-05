# 🧠 MindWell — Personal Mood & Productivity Tracker (C++)

**MindWell** is a console-based mental wellness and personal task management application built in C++. It combines core **Data Structures and Algorithms (DSA)** with persistent file handling to help users log daily moods, receive tailored self-care suggestions, manage prioritized tasks, and generate cumulative wellness reports.

---

## ✨ Key Features

* **User Authentication & Security:** Secure registration and login system utilizing a custom **Hash Table** for fast credential lookup and **XOR Cipher** encryption for password protection.
* **Smart Mood Logging & AI Suggestions:** Logs emotional states with timestamps and reasons, offering randomized, context-aware wellness tips across 7 mood categories (Sad, Happy, Angry, Anxious, Tired, Bored, and General).
* **Interactive Mood History Management:**
  * View complete mood logs in reverse-chronological order (latest first).
  * Search historical entries by partial or full date.
  * Attach future reflection notes to past entries.
  * **Undo Support:** Delete the most recent mood entry and restore it anytime using a **Stack**-based undo mechanism.
* **Priority Task Manager:** Add tasks with priority levels (`1` = Highest, `10` = Lowest) and always access or complete the most urgent task first using a **Min-Heap**.
* **Mood Prediction & Cumulative Reports:** Generates productivity/self-care predictions based on recent emotional trends and exports cumulative session summaries to a user-specific `.txt` report file.
* **Persistent Storage:** Automatically saves and reloads user accounts (`MindWell_Users.txt`) and mood logs (`MindWell_MoodHistory.txt`) across sessions.

---

## 🏗️ Data Structures Used

| Data Structure | Component / Class | Purpose in Project |
| :--- | :--- | :--- |
| **Doubly Linked List** | `MoodHistory` (`MoodNode`) | Stores chronological mood logs, enabling backward traversal (latest-first display), date searching, and node deletion/restoration. |
| **Min-Heap (Priority Queue)** | `TaskManager` (`priority_queue`) | Orders user tasks by priority value (`1` to `10`) so the highest-priority task is always retrieved in $O(1)$ time. |
| **Binary Search Tree (BST)** | `UserBST` (`UserNode`) | Organizes registered user profiles alphabetically by username for efficient $O(\log n)$ user lookup. |
| **Hash Table** | `AuthHashTable` | Maps usernames via an ASCII-sum hash function (`mod 10`) with separate chaining (`std::vector`) for rapid login authentication. |
| **Stack** | `undoStack` (`std::stack`) | Implements LIFO (Last-In, First-Out) storage for deleted mood entries to support the **Undo Delete** feature. |

---

## 📂 Generated Files

When running the application, the following text files are created automatically in the working directory:

1. `MindWell_Users.txt` — Stores registered usernames, passwords, emails, and registration timestamps.
2. `MindWell_MoodHistory.txt` — Stores pipe-delimited (`User|Date|Mood|Reason`) mood records for cross-session persistence.
3. `<username>_Report.txt` — Appends formatted weekly/session status reports containing the user's latest mood, pending priority tasks, and insights.

---

## 🚀 Getting Started

### Prerequisites
* A C++ compiler supporting C++11 or later (`g++`, `clang++`, or MSVC).

### Compilation & Execution

1. **Clone the repository** (or save the source code as `main.cpp`):
   ```bash
   git clone [https://github.com/](https://github.com/)<your-username>/MindWell.git
   cd MindWell
