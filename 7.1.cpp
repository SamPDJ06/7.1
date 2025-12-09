// 7.1.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <cstdlib>

using namespace std;

const int TOTAL_QUESTIONS = 20;

void getAnswers(const string& filename, char answersArray[]);
int gradeExam(const char correctAnswers[], const char studentAnswers[], int missedQuestions[], char missedDetails[][2]);
void writeReport(const int missedQuestions[], int totalMissed, const char missedDetails[][2]);

int main() {
    char correctAnswers[TOTAL_QUESTIONS];
    char studentAnswers[TOTAL_QUESTIONS];
    int missedQuestions[TOTAL_QUESTIONS];
    char missedDetails[TOTAL_QUESTIONS][2];

    getAnswers("CorrectAnswers.txt", correctAnswers);
    getAnswers("StudentAnswers.txt", studentAnswers);

    int totalMissed = gradeExam(correctAnswers, studentAnswers, missedQuestions, missedDetails);

    writeReport(missedQuestions, totalMissed, missedDetails);

    return 0;
}

// Function Definitions

/*
 Reads answers from a specified file into a character array.
 */
void getAnswers(const string& filename, char answersArray[]) {
    ifstream inputFile(filename);

    if (!inputFile.is_open()) {
        cerr << "Error: Could not open file " << filename << ". Terminating program." << endl;
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < TOTAL_QUESTIONS; ++i) {
        if (!(inputFile >> answersArray[i])) {
            cerr << "Error: Not enough answers found in " << filename << ". Expected 20 answers." << endl;
            inputFile.close();
            exit(EXIT_FAILURE);
        }
    }

    inputFile.close();
}

/*
 gradeExam: Compares the student's answers to the correct answers.
 */
int gradeExam(const char correctAnswers[], const char studentAnswers[], int missedQuestions[], char missedDetails[][2]) {
    int totalMissed = 0;
    int missedIndex = 0;

    for (int i = 0; i < TOTAL_QUESTIONS; ++i) {
        if (correctAnswers[i] != studentAnswers[i]) {
            missedQuestions[missedIndex] = i + 1;
            missedDetails[missedIndex][0] = correctAnswers[i];
            missedDetails[missedIndex][1] = studentAnswers[i];

            missedIndex++;
            totalMissed++;
        }
    }

    return totalMissed;
}

/*
 writeReport: Calculates the grade, determines pass/fail status, and displays the final report.
 */
void writeReport(const int missedQuestions[], int totalMissed, const char missedDetails[][2]) {
    int totalCorrect = TOTAL_QUESTIONS - totalMissed;
    double percentage = (static_cast<double>(totalCorrect) / TOTAL_QUESTIONS) * 100.0;

    cout << "\n--- Exam Grade Report ---" << endl;

    if (totalMissed > 0) {
        cout << "Questions missed by the student:" << endl;
        for (int i = 0; i < totalMissed; ++i) {
            cout << "  Question " << setw(2) << missedQuestions[i]
                << ": Correct Answer = " << missedDetails[i][0]
                << ", Student Answer = " << missedDetails[i][1] << endl;
        }
    }
    else {
        cout << "The student answered all questions correctly!" << endl;
    }

    cout << fixed << setprecision(2);
    cout << "\nTotal number of questions missed: " << totalMissed << " out of " << TOTAL_QUESTIONS << endl;
    cout << "Percentage of questions answered correctly: " << percentage << "%" << endl;

    if (percentage >= 70.0) {
        cout << "Result: Student PASSED the exam." << endl;
    }
    else {
        cout << "Result: Student FAILED the exam." << endl;
    }

    cout << "-------------------------" << endl;
}