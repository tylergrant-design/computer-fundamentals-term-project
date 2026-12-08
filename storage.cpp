#include <iostream>
#include <fstream>
#include <sstream>
#include <ctime>
#include "storage.h"
#include "helpers.h"
#include "globals.h"
using namespace std;

void load_class_list()
{
    ifstream file("data/class_list.csv");
    if (!file)
    {
        cout << "Cannot open class_list.csv\n";
        return;
    }

    string line;
    int row = 0;
    while (getline(file, line))
    {
        row++;
        if (trim(line).empty())
            continue;

        // Tab-separated, in the order: banner first last
        stringstream ss(line);
        string banner, first, last;
        getline(ss, banner, '\t');
        getline(ss, first, '\t');
        getline(ss, last, '\t');
        banner = trim(banner);
        first = trim(first);
        last = trim(last);

        // Skip a row with a bad banner number or a missing name (for example a header row)
        if (!is_banner(banner) || first.empty() || last.empty())
        {
            cout << "Skipped bad row " << row << " in class_list.csv\n";
            continue;
        }
        class_list.push_back(Student(first, last, banner));
    }
}
void load_registered()
{
    ifstream file("data/registered.csv");
    if (!file)
    {
        cout << "Cannot open registered.csv\n";
        return;
    }

    string line;
    int row = 0;
    while (getline(file, line))
    {
        row++;
        if (trim(line).empty())
            continue;

        // Comma-separated, in the order: first,last,banner,barcode
        stringstream ss(line);
        string first, last, banner, barcode;
        getline(ss, first, ',');
        getline(ss, last, ',');
        getline(ss, banner, ',');
        getline(ss, barcode, ',');
        first = trim(first);
        last = trim(last);
        banner = trim(banner);
        barcode = trim(barcode);

        // Skip a row with a missing name, a bad banner number or a bad barcode
        if (first.empty() || last.empty() || !is_banner(banner) || !is_barcode(barcode))
        {
            cout << "Skipped bad row " << row << " in registered.csv\n";
            continue;
        }

        // Banner number and barcode are 1 to 1. Skip a row that uses one of them again.
        // Linear search, because registered_list is not sorted yet.
        bool duplicate = false;
        for (size_t i = 0; i < registered_list.size(); i++)
        {
            if (registered_list[i].getBanner() == banner || registered_list[i].getBarcode() == barcode)
                duplicate = true;
        }
        if (duplicate)
        {
            cout << "Skipped duplicate row " << row << " in registered.csv\n";
            continue;
        }
        registered_list.push_back(RegisteredStudent(first, last, banner, barcode));
    }
}
bool save_registered(RegisteredStudent s)
{
    ofstream file("data/registered.csv", ios::app);
    if (!file)
    {
        return false;
    }
    file << s.toCsv() << "\n";
    return file.good();
}
bool save_attendance(RegisteredStudent s)
{
    string filename = attendance_file();
    if (filename.empty())
    {
        return false;
    }

    // Timestamp of the check-in: YYYY-MM-DD HH:MM:SS
    time_t now = time(nullptr);
    const tm *local = localtime(&now);
    char timestamp[20];
    if (local == nullptr || strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", local) == 0)
    {
        return false;
    }

    ofstream log(filename, ios::app);
    if (!log)
    {
        return false;
    }
    // One row per check-in: banner, name, timestamp
    log << s.getBanner() << ", " << s.getFirst() << " " << s.getLast() << ", " << timestamp << '\n';
    log.close();
    return log.good();
}
string attendance_file()
{
    time_t now = time(nullptr);
    const tm *today = localtime(&now);
    char date[11];
    if (today == nullptr || strftime(date, sizeof(date), "%Y-%m-%d", today) == 0)
        return "";
    return string("data/Attendance_") + date + ".txt";
}
bool print_attendance()
{
    string filename = attendance_file();
    if (filename.empty())
        return false;
    ifstream log(filename);
    if (!log)
        return false;
    string row;
    while (getline(log, row))
        cout << row << "\n";
    return true;
}
