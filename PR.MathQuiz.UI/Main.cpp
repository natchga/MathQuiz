#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

vector<string> readQuestionsFromFile(const string& filename) {
    vector<string> questions;
    ifstream inputFile(filename);

    if (!inputFile.is_open()) {
        cout << "Error: Could not open file " << filename << "\n";
        return questions;
    }

    string line;
    while (getline(inputFile, line)) {
        if (!line.empty()) {
            questions.push_back(line);
        }
    }

    inputFile.close();
    return questions;
}

void saveResultsToFile(const vector<string>& questions, const vector<int>& userAnswers, const string& filename) {
    ofstream outputFile(filename);

    if (!outputFile.is_open()) {
        cout << "Error: Could not create file " << filename << "\n";
        return;
    }

    for (size_t i = 0; i < questions.size(); i++) {
        outputFile << questions[i] << " = " << userAnswers[i] << "\n";
    }

    outputFile.close();
}

int main() {

    srand(time(NULL));

    vector<string> allQuestions = readQuestionsFromFile("questions.txt");

    if (allQuestions.empty()) {
        cout << "No questions found. Please create a 'questions.txt' file with math problems.\n";
        return 1;
    }

    cout << "Welcome to the Math Quiz!\n\n";

    vector<string> selectedQuestions;
    vector<int> userAnswers;

    for (int i = 0; i < 3; i++) {
        // This generates a # based on amount of questions in the txt file instead of hard-coding a # like:  int randomNumber = rand() % 10 + 1
        int randomIndex = rand() % allQuestions.size();
        string question = allQuestions[randomIndex];
        selectedQuestions.push_back(question);

        cout << "Question " << (i + 1) << ": " << question << " =\n";
        cout << "Enter your answer: ";

        int userAnswer;
        cin >> userAnswer;
        userAnswers.push_back(userAnswer);
        cout << "\n";
    }

    saveResultsToFile(selectedQuestions, userAnswers, "QuizResults.txt");

    cout << "Results saved to QuizResults.txt\n";

    return 0;
}