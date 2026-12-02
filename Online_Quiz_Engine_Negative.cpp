#include <iostream>
#include <vector>
#include <string>
using namespace std;

// BASE CLASS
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

    virtual ~Question()
    {
    }
};

// DERIVED CLASS 1: SINGLE CHOICE
class SingleChoice : public Question
{
    string options[4];
    int answer;

public:
    SingleChoice(string q, string op[], int a)
        : Question(q)
    {
        for (int i = 0; i < 4; i++)
        {
            options[i] = op[i];
        }

        answer = a;
    }

    void display() override
    {
        cout << "\n" << question << endl;

        for (int i = 0; i < 4; i++)
        {
            cout << i + 1 << ". " << options[i] << endl;
        }
    }

    int evaluate() override
    {
        int choice;

        cout << "Enter answer (1-4, 0 to skip): ";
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

// DERIVED CLASS 2: MULTIPLE SELECT
class MultipleSelect : public Question
{
    string options[4];
    int answers[4];

public:
    MultipleSelect(string q, string op[], int a[])
        : Question(q)
    {
        for (int i = 0; i < 4; i++)
        {
            options[i] = op[i];
            answers[i] = a[i];
        }
    }

    void display() override
    {
        cout << "\n" << question << endl;

        for (int i = 0; i < 4; i++)
        {
            cout << i + 1 << ". " << options[i] << endl;
        }

        cout << "Enter 1 to select and 0 not to select.\n";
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

// DERIVED CLASS 3: TRUE FALSE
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

        cout << "Enter answer (1 or 2, 0 to skip): ";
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

// MAIN FUNCTION
int main()
{
    vector<Question*> quiz;

    int n, type;

    cout << "\n================================";
    cout << "\n       ONLINE QUIZ ENGINE";
    cout << "\n================================";

    cout << "\nEnter number of questions: ";
    cin >> n;

    // USER CREATES QUESTIONS
    for (int i = 0; i < n; i++)
    {
        string q;
        string options[4];
        int answer;

        cout << "\nCreate Question " << i + 1 << endl;

        cout << "\nSelect Question Type:";
        cout << "\n1. Single Choice";
        cout << "\n2. Multiple Select";
        cout << "\n3. True/False";

        cout << "\nEnter choice: ";
        cin >> type;

        cin.ignore();

        cout << "Enter your question: ";
        getline(cin, q);

        // SINGLE CHOICE
        if (type == 1)
        {
            for (int j = 0; j < 4; j++)
            {
                cout << "Enter option " << j + 1 << ": ";
                getline(cin, options[j]);
            }

            cout << "Enter correct option (1-4): ";
            cin >> answer;

            quiz.push_back(new SingleChoice(q, options, answer));
        }

        // MULTIPLE SELECT
        else if (type == 2)
        {
            for (int j = 0; j < 4; j++)
            {
                cout << "Enter option " << j + 1 << ": ";
                getline(cin, options[j]);
            }

            int correct[4];

            cout << "\nEnter 1 for correct option and 0 for wrong option:\n";

            for (int j = 0; j < 4; j++)
            {
                cout << "Option " << j + 1 << ": ";
                cin >> correct[j];
            }

            quiz.push_back(new MultipleSelect(q, options, correct));
        }

        // TRUE FALSE
        else if (type == 3)
        {
            cout << "Enter correct answer (1=True, 2=False): ";
            cin >> answer;

            quiz.push_back(new TrueFalse(q, answer));
        }

        else
        {
            cout << "Invalid question type! Try again.\n";
            i--;
        }
    }

    // ATTEMPT QUIZ
    int totalMarks = 0;
    int correct = 0;
    int partial = 0;
    int wrong = 0;
    int unanswered = 0;

    cout << "\n\n================================";
    cout << "\n          START QUIZ";
    cout << "\n================================";

    for (int i = 0; i < quiz.size(); i++)
    {
        cout << "\n\nQuestion " << i + 1 << ":";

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

    // FINAL SCORECARD
    cout << "\n\n================================";
    cout << "\n          FINAL SCORECARD";
    cout << "\n================================";

    cout << "\nCorrect Answers       : " << correct;
    cout << "\nPartially Correct     : " << partial;
    cout << "\nWrong Answers         : " << wrong;
    cout << "\nUnanswered Questions  : " << unanswered;

    cout << "\nTotal Marks           : " << totalMarks;
    cout << " / " << n * 4;

    cout << "\n================================\n";

    // DELETE OBJECTS
    for (int i = 0; i < quiz.size(); i++)
    {
        delete quiz[i];
    }

    return 0;
}