#include <windows.h>
#include <iostream>
#include <string>
#include <sstream>

using namespace std;

int APIENTRY wWinMain(HINSTANCE hInst, HINSTANCE, LPWSTR, int nCmdShow) {
    try
    {
        AllocConsole();
        FILE* f;
        freopen_s(&f, "CONOUT$", "w", stdout); 
        freopen_s(&f, "CONIN$", "r", stdin);   

        wstring bin_file_name, text_file_name;
        int number;
        double payment_per_hours;
        wcout << L"Binary file name: ";
        wcin >> bin_file_name;
        wcout << L"Number of entries: ";
        wcin >> number;

        wstringstream cmdLine;
        cmdLine << L"Creator.exe" << L" " << bin_file_name << L" " << number;
        wstring cmdLineStr = cmdLine.str();
        LPCWSTR cmdLineW = cmdLineStr.c_str();
        STARTUPINFO si = { sizeof(si) };
        PROCESS_INFORMATION pi;
        if (!CreateProcess(NULL, (LPWSTR)cmdLineW, NULL, NULL, FALSE, CREATE_NEW_CONSOLE, NULL, NULL, &si, &pi))
        {
            throw runtime_error("Process creation error!");
        }
        WaitForSingleObject(pi.hProcess, INFINITE);
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);

        wcout << "Report file name: ";
        wcin >> text_file_name;
        wcout << "Payment per hour of work: ";
        wcin >> payment_per_hours;

        cmdLine.str(wstring{});
        cmdLine.clear();
        cmdLine << L"Reporter.exe" << L" " << bin_file_name << L" " << text_file_name << L" " << payment_per_hours;
        cmdLineStr = cmdLine.str();
        cmdLineW = cmdLineStr.c_str();
        ZeroMemory(&pi, sizeof(pi));
        ZeroMemory(&si, sizeof(si));
        si.cb = sizeof(si);
        if (!CreateProcess(NULL, (LPWSTR)cmdLineW, NULL, NULL, FALSE, CREATE_NEW_CONSOLE, NULL, NULL, &si, &pi))
        {
            throw runtime_error("Process creation error!");
        }
        WaitForSingleObject(pi.hProcess, INFINITE);
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);

        FreeConsole();
    }
    catch (const exception& e)
    {
        wcout << e.what()<< endl;
        system("pause");
    }
    return 0;
}
