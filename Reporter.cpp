#include <iostream>
#include <fstream>
#include <string>
#include "../Employee.h"

using namespace std;

class Bin_and_text_files
{
private:
	ifstream Bin_file;
	ofstream Text_file;
public:

	Bin_and_text_files()
	{}

	Bin_and_text_files(string& bin_file_name, string& report_file_name)
	{
		Bin_file.open(bin_file_name, ios::in | ios::binary);
		if (!Bin_file.is_open())
		{
			throw runtime_error("Binary file opening error!");
		}

		Text_file.open(report_file_name, ios::trunc);
		if (!Text_file.is_open())
		{
			throw runtime_error("The report text file opening error!");
		}
	}

	int Read_massive_size_from_binary_file()
	{
		int massive_size = 0;
		Bin_file.read((char*)&massive_size, sizeof(massive_size));
		return massive_size;
	}

	void Read_from_binary_file(string& bin_file_name, employee* read_from_bin_file_massive, int& number)
	{
		for (int i = 0; i < number; i++)
		{
			Bin_file.read((char*)&read_from_bin_file_massive[i].num, sizeof(read_from_bin_file_massive[i].num));
			for (int j = 0; j < 10; j++)
			{
				Bin_file.read((char*)&read_from_bin_file_massive[i].name[j], sizeof(char));
			}
			Bin_file.read((char*)&read_from_bin_file_massive[i].hours, sizeof(read_from_bin_file_massive[i].hours));
		}

		Bin_file.close();
	}

	void Write_to_text_file(string& report_file_name, employee* read_from_bin_file_massive, string& bin_file_name, int& number, double payment_per_hours)
	{
		Text_file << "File Report: " << bin_file_name << "\n";
		for (int i = 0; i < number; i++)
		{
			Text_file << read_from_bin_file_massive[i].num;
			Text_file << " " << read_from_bin_file_massive[i].name;
			Text_file << " " << read_from_bin_file_massive[i].hours;
			Text_file << " " << (read_from_bin_file_massive[i].hours * payment_per_hours) << "\n";
		}

		Text_file.close();
	}

};
int main(int argc, char* argv[])
{
	try
	{
		string bin_file_name = argv[1];
		string text_file_name = argv[2];
		double payment_per_hours = stod(argv[3]);

		Bin_and_text_files object(bin_file_name, text_file_name);
		int massive_size = object.Read_massive_size_from_binary_file();
		employee* read_from_bin_file_massive = new employee[massive_size];

		object.Read_from_binary_file(bin_file_name, read_from_bin_file_massive, massive_size);
		object.Write_to_text_file(text_file_name, read_from_bin_file_massive, bin_file_name, massive_size, payment_per_hours);
	}
	catch (const exception& e)
	{
		wcout << e.what();
		system("pause");
	}
	return 0;
}
