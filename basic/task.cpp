#include <iostream>
#include <string>
using namespace std;

class Task
{
private:
    int id;
    string title;
    bool done;

public:
    Task(int id, string title)
    {
        this->id = id;
        this->title = title;
        this->done = false;
    }
    int getId()
    {
        return id;
    }
    string getTitle()
    {
        return title;
    }
    bool isDone()
    {
        return done;
    }

    void complete()
    {
        done = true;
    }

    string summary()
    {
        if (done)
        {
            return "[✔]" + title;
        }
        else
        {
            return "[ ]" + title;
        }
    }
};
int main()
{
    Task t1(1, "C++の勉強");

    cout << t1.summary() << endl;

    t1.complete();

    cout << t1.summary() << endl;

    return 0;
}