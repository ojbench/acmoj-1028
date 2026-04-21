#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <map>
#include <cmath>
#include <iomanip>

using namespace std;

struct Student {
    string name;
    string gender;
    string className;
    int scores[9];
    int sumScores;
    int avgScore; // rounded down average
    int originalIndex;
    int rank;

    bool operator<(const Student& other) const {
        if (avgScore != other.avgScore) {
            return avgScore > other.avgScore;
        }
        for (int i = 0; i < 9; ++i) {
            if (scores[i] != other.scores[i]) {
                return scores[i] > other.scores[i];
            }
        }
        return name < other.name;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    map<string, int> studentMap;
    vector<Student> students;
    vector<Student*> rankedStudents;
    bool started = false;
    string command;

    while (cin >> command) {
        if (command == "ADD") {
            string name, gender, className;
            int scores[9];
            cin >> name >> gender >> className;
            for (int i = 0; i < 9; ++i) cin >> scores[i];

            if (started) {
                cout << "[Error]Cannot add student now." << endl;
            } else if (studentMap.count(name)) {
                cout << "[Error]Add failed." << endl;
            } else {
                Student s;
                s.name = name;
                s.gender = gender;
                s.className = className;
                s.sumScores = 0;
                for (int i = 0; i < 9; ++i) {
                    s.scores[i] = scores[i];
                    s.sumScores += scores[i];
                }
                s.avgScore = s.sumScores / 9;
                s.originalIndex = students.size();
                s.rank = -1;
                students.push_back(s);
                studentMap[name] = s.originalIndex;
            }
        } else if (command == "START") {
            started = true;
            rankedStudents.clear();
            for (int i = 0; i < students.size(); ++i) {
                rankedStudents.push_back(&students[i]);
            }
            sort(rankedStudents.begin(), rankedStudents.end(), [](Student* a, Student* b) {
                return *a < *b;
            });
            for (int i = 0; i < rankedStudents.size(); ++i) {
                rankedStudents[i]->rank = i + 1;
            }
        } else if (command == "UPDATE") {
            string name;
            int code, score;
            cin >> name >> code >> score;
            if (studentMap.count(name)) {
                int idx = studentMap[name];
                students[idx].sumScores -= students[idx].scores[code];
                students[idx].scores[code] = score;
                students[idx].sumScores += score;
                students[idx].avgScore = students[idx].sumScores / 9;
            } else {
                cout << "[Error]Update failed." << endl;
            }
        } else if (command == "FLUSH") {
            rankedStudents.clear();
            for (int i = 0; i < students.size(); ++i) {
                rankedStudents.push_back(&students[i]);
            }
            sort(rankedStudents.begin(), rankedStudents.end(), [](Student* a, Student* b) {
                return *a < *b;
            });
            for (int i = 0; i < rankedStudents.size(); ++i) {
                rankedStudents[i]->rank = i + 1;
            }
        } else if (command == "PRINTLIST") {
            for (int i = 0; i < rankedStudents.size(); ++i) {
                cout << rankedStudents[i]->rank << " "
                     << rankedStudents[i]->name << " "
                     << rankedStudents[i]->gender << " "
                     << rankedStudents[i]->className << " "
                     << rankedStudents[i]->avgScore << endl;
            }
        } else if (command == "QUERY") {
            string name;
            cin >> name;
            if (studentMap.count(name) && students[studentMap[name]].rank != -1) {
                cout << students[studentMap[name]].rank << endl;
            } else {
                cout << "[Error]Query failed." << endl;
            }
        } else if (command == "END") {
            break;
        }
    }

    return 0;
}
