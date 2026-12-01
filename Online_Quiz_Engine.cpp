
#include <iostream>
#include <vector>
using namespace std;

// Base Class
class Question
{
protected:
    string question;
    const int correctMark;
    const int negativeMark;
    string status;

public:
    Question(string q) : question(q), correctMark(4), negativeMark(1)
    {
        status = "Unanswered";
    }

    virtual void display() = 0;
    virtual int evaluate() = 0;

    string getStatus()
    {
        return status;
    }

    virtual ~Question() {}
};

// 1. Single Choice Question
class SingleChoice : public Question
{
    int answer;

public:
    SingleChoice(string q, int a) : Question(q)
    {
        answer = a;
    }

    void display() override
    {
        cout << "\n" << question << endl;
        cout << "1. Python\n2. Java\n3. C++\n4. HTML\n";
    }

    int evaluate() override
    {
        int choice;
        cout << "Enter your answer (1-4, 0 to skip): ";
        cin >> choice;

        if (choice == 0)
        {
            status = "Unanswered";
            return 0;
        }
        else if (choice == answer)
        {
            status = "Correct";
            return correctMark;
        }
        else
        {
            status = "Wrong";
            return -negativeMark;
        }
    }
};

// 2. Multiple Select Question
class MultipleSelect : public Question
{
    int answers[4];

public:
    MultipleSelect(string q, int a[])
        : Question(q)
    {
        for (int i = 0; i < 4; i++)
        {
            answers[i] = a[i];
        }
    }

    void display() override
    {
        cout << "\n" << question << endl;
        cout << "1. CPU\n2. RAM\n3. Keyboard\n4. Monitor\n";
        cout << "Enter 1 for select and 0 for not select.\n";
    }

    int evaluate() override
    {
        int choice[4];
        int score = 0;
        bool selected = false;

        for (int i = 0; i < 4; i++)
        {
            cout << "Select option " << i + 1 << "? ";
            cin >> choice[i];

            if (choice[i] == 1)
            {
                selected = true;

                if (answers[i] == 1)
                    score += 2;
                else
                    score -= negativeMark;
            }
        }

        if (!selected)
        {
            status = "Unanswered";
            return 0;
        }

        if (score > correctMark)
            score = correctMark;

        if (score == correctMark)
            status = "Correct";
        else if (score > 0)
            status = "Partially Correct";
        else
            status = "Wrong";

        return score;
    }
};

// 3. True / False Question
class TrueFalse : public Question
{
    int answer;

public:
    TrueFalse(string q, int a) : Question(q)
    {
        answer = a;
    }

    void display() override
    {
        cout << "\n" << question << endl;
        cout << "1. True\n2. False\n";
    }

    int evaluate() override
    {
        int choice;
        cout << "Enter your answer (1 or 2, 0 to skip): ";
        cin >> choice;

        if (choice == 0)
        {
            status = "Unanswered";
            return 0;
        }
        else if (choice == answer)
        {
            status = "Correct";
            return correctMark;
        }
        else
        {
            status = "Wrong";
            return -negativeMark;
        }
    }
};

// Main Function
int main()
{
    vector<Question*> quiz;

    // Creating questions
    quiz.push_back(new SingleChoice(
        "Which language is used for OOP?", 3));

    int correctOptions[4] = {1, 1, 0, 0};

    quiz.push_back(new MultipleSelect(
        "Which are input/output devices?", correctOptions));

    quiz.push_back(new TrueFalse(
        "C++ supports inheritance?", 1));

    int totalMarks = 0;
    int correct = 0;
    int partial = 0;
    int wrong = 0;
    int unanswered = 0;

    cout << "\n===== ONLINE QUIZ ENGINE =====\n";

    for (int i = 0; i < quiz.size(); i++)
    {
        cout << "\nQuestion " << i + 1 << ": ";

        quiz[i]->display();

        int marks = quiz[i]->evaluate();

        totalMarks += marks;

        if (quiz[i]->getStatus() == "Correct")
            correct++;
        else if (quiz[i]->getStatus() == "Partially Correct")
            partial++;
        else if (quiz[i]->getStatus() == "Wrong")
            wrong++;
        else
            unanswered++;
    }

    // Final Scorecard
    cout << "\n\n===== FINAL SCORECARD =====\n";

    cout << "Correct Answers       : " << correct << endl;
    cout << "Partially Correct     : " << partial << endl;
    cout << "Wrong Answers         : " << wrong << endl;
    cout << "Unanswered Questions  : " << unanswered << endl;

    cout << "Total Marks           : " << totalMarks << " / 12" << endl;

    cout << "===========================\n";

    // Freeing memory
    for (int i = 0; i < quiz.size(); i++)
    {
        delete quiz[i];
    }

    return 0;
}
