#include <iostream>
#include <fstream>
#include <string>
#include "../Employee.h"

using namespace std;

class Binary_file
{
private:
    ofstream fout;
public:

    Binary_file()
    {}

    Binary_file(string& file_name)
    {
        fout.open(file_name, ios::out | ios::binary | ios::trunc);
        if (!fout.is_open())
        {
            throw runtime_error("Binary file opening error!");
        }
    }

    void Input(employee* massive, int massive_size)
    {
        cout << "Enter the employee's number, name, and number of hours worked:" << endl;
        for (int i = 0; i < massive_size; i++)
        {
            cin >> massive[i].num;
            cin >> massive[i].name;
            cin >> massive[i].hours;
        }
    }

    void Write_to_file(employee* massive, int massive_size)
    {
        fout.write((char*)&massive_size, sizeof(massive_size));
        for (int i = 0; i < massive_size; i++)
        {
            fout.write((char*)&massive[i].num, sizeof(massive[i].num));
            for (int j = 0; j < 10; j++)
            {
                fout.write((char*)&massive[i].name[j], sizeof(massive[i].name[j]));
            }
            fout.write((char*)&massive[i].hours, sizeof(massive[i].hours));
        }

        fout.close();
    }

};
int main(int argc, char* argv[])
{
    try
    {
        string file_name = argv[1];
        int number = stoi(argv[2]);

        Binary_file bin_file(file_name);
        employee* massive = new employee[number];
        bin_file.Input(massive, number);
        bin_file.Write_to_file(massive, number);
    }
    catch (const exception& e)
    {
        wcout << e.what();
        system("pause");
    }
    return 0;
}
