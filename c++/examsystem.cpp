#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
using namespace std;

class InvalidScoreException : public exception {
private:
    string message;
public:
    explicit InvalidScoreException(const string& msg) : message(msg) {}
    const char* what() const noexcept override { return message.c_str(); }
};

class ExamTimeoutException : public exception {
private:
    string message;
public:
    explicit ExamTimeoutException(const string& msg) : message(msg) {}
    const char* what() const noexcept override { return message.c_str(); }
};

class Exam {
protected:
    int examID;
    string subject;
    int duration;

public:
    Exam(int examID, const string& subject, int duration)
        : examID(examID), subject(subject), duration(duration) {}

    virtual ~Exam() {}

    virtual double gradeExam() const = 0;

    int    getExamID()   const { return examID;   }
    string getSubject()  const { return subject;  }
    int    getDuration() const { return duration; }

    virtual void displayInfo() const {
        cout << "Exam ID: " << examID
             << " | Subject: " << subject
             << " | Duration: " << duration << " min";
    }
};

class MultipleChoiceExam : public Exam {
private:
    vector<string> questions;
    vector<int> studentAnswers;
    vector<int> correctAnswers;

public:
    MultipleChoiceExam(int examID, const string& subject, int duration,
                       const vector<string>& questions,
                       const vector<int>& correctAnswers)
        : Exam(examID, subject, duration),
          questions(questions), correctAnswers(correctAnswers)
    {
        if (questions.size() != correctAnswers.size())
            throw invalid_argument("Questions and answers count mismatch.");
    }

    ~MultipleChoiceExam() override {}

    void submitAnswers(const vector<int>& answers, int timeTaken) {
        if (timeTaken > duration)
            throw ExamTimeoutException(
                "Time taken (" + to_string(timeTaken) + " min) exceeds the allowed duration (" + to_string(duration) + " min).");

        if (answers.size() != questions.size())
            throw InvalidScoreException(
                "Expected " + to_string(questions.size()) + " answers but received " + to_string(answers.size()) + ".");

        for (int ans : answers) {
            if (ans < 1 || ans > 4)
                throw InvalidScoreException(
                    "Answer value " + to_string(ans) + " is invalid. Options must be between 1 and 4.");
        }

        studentAnswers = answers;
    }

    double gradeExam() const override {
        if (studentAnswers.empty())
            throw InvalidScoreException("No answers have been submitted yet.");

        int correct = 0;
        for (size_t i = 0; i < questions.size(); i++) {
            if (studentAnswers[i] == correctAnswers[i]) correct++;
        }
        return (static_cast<double>(correct) / questions.size()) * 100.0;
    }

    void displayInfo() const override {
        Exam::displayInfo();
        cout << " | Type: Multiple Choice | Questions: " << questions.size() << "\n";
    }
};

class EssayExam : public Exam {
private:
    string topic;
    double manualScore;
    bool isGraded;

public:
    EssayExam(int examID, const string& subject, int duration, const string& topic)
        : Exam(examID, subject, duration), topic(topic), manualScore(0.0), isGraded(false) {}

    ~EssayExam() override {}

    void assignScore(double score, int timeTaken) {
        if (timeTaken > duration)
            throw ExamTimeoutException("Submission rejected — time limit exceeded.");

        if (score < 0.0 || score > 100.0)
            throw InvalidScoreException(
                "Score " + to_string(score) + " is out of the valid range (0-100).");

        manualScore = score;
        isGraded = true;
    }

    double gradeExam() const override {
        if (!isGraded)
            throw InvalidScoreException("This essay has not been graded yet.");
        return manualScore;
    }

    string getTopic() const { return topic; }

    void displayInfo() const override {
        Exam::displayInfo();
        cout << " | Type: Essay | Topic: " << topic << "\n";
    }
};

void runAndGrade(Exam* exam) {
    exam->displayInfo();
    try {
        double grade = exam->gradeExam();
        cout << "  -> Grade: " << grade << "%\n\n";
    }
    catch (const InvalidScoreException& e) {
        cerr << "  [InvalidScoreException] " << e.what() << "\n\n";
    }
    catch (const ExamTimeoutException& e) {
        cerr << "  [ExamTimeoutException] " << e.what() << "\n\n";
    }
    catch (const exception& e) {
        cerr << "  [Exception] " << e.what() << "\n\n";
    }
}

int main() {
    cout << "===== University Online Exam System =====\n\n";

    vector<string> mcqQuestions = {
        "What does OOP stand for?",
        "Which keyword defines a class in C++?",
        "What is polymorphism?",
        "Which of these is a pure virtual function syntax?"
    };
    vector<int> correctAnswers = {2, 1, 3, 4};

    MultipleChoiceExam* mcq = nullptr;
    try {
        mcq = new MultipleChoiceExam(101, "C++ Programming", 60, mcqQuestions, correctAnswers);
        vector<int> studentAnswers = {2, 1, 2, 4};
        mcq->submitAnswers(studentAnswers, 45);
    }
    catch (const exception& e) {
        cerr << "[Setup Error] " << e.what() << "\n";
    }

    cout << "--- Test 1: Normal MCQ Grading ---\n";
    if (mcq) runAndGrade(mcq);

    cout << "--- Test 2: MCQ Timeout Exception ---\n";
    if (mcq) {
        try {
            vector<int> lateAnswers = {1, 1, 1, 1};
            mcq->submitAnswers(lateAnswers, 90);
        }
        catch (const ExamTimeoutException& e) {
            cerr << "  [Caught] " << e.what() << "\n\n";
        }
    }

    cout << "--- Test 3: Invalid Answer Exception ---\n";
    if (mcq) {
        try {
            vector<int> badAnswers = {1, 5, 2, 3};
            mcq->submitAnswers(badAnswers, 30);
        }
        catch (const InvalidScoreException& e) {
            cerr << "  [Caught] " << e.what() << "\n\n";
        }
    }

    EssayExam* essay = new EssayExam(202, "Software Engineering", 90,
                                     "Discuss the principles of OOP with examples.");

    cout << "--- Test 4: Normal Essay Grading ---\n";
    try {
        essay->assignScore(78.5, 85);
    }
    catch (const exception& e) {
        cerr << "[Grading Error] " << e.what() << "\n";
    }
    runAndGrade(essay);

    cout << "--- Test 5: Invalid Essay Score Exception ---\n";
    {
        EssayExam* badEssay = new EssayExam(203, "History", 60, "World War II");
        try {
            badEssay->assignScore(150.0, 50);
        }
        catch (const InvalidScoreException& e) {
            cerr << "  [Caught] " << e.what() << "\n\n";
        }
        delete badEssay;
    }

    delete mcq;
    delete essay;

    return 0;
}