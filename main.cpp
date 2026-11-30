// Tyler Grant B01097745
// Brady Buffet B01000126

#include <iostream>
#include <string>
#include <vector>
#include "student.h"
#include "globals.h"
#include "helpers.h"
#include "storage.h"
#include "capture.h"

using namespace std;

enum class Mode
{
    Attendance,
    Registration,
    Request
};
enum class RegResult
{
    WrongMode,
    NotInClassList,
    AlreadyRegistered,
    SaveFailed,
    Ok
};
enum class CheckInResult
{
    WrongMode,
    BadScan,
    NotRegistered,
    SaveFailed,
    Ok
};

// ========== Data Stores ==========
Mode current_mode = Mode::Attendance;
vector<Student> class_list;
vector<RegisteredStudent> registered_list;

// ========== Set Operating Mode ==========
/**
 * @brief Updates current_mode.
 * @param selection The desired mode.
 * @return false if selection is not in Mode.
 */
bool mode_selection(string selection);

// ========== Register Student ==========
/**
 * @brief Registers a student on the class list.
 * @param s The student to register.
 * @param barcode The scanned barcode.
 * @return RegResult status.
 */
RegResult register_student(Student s, string barcode);

// ========== Check-in Student ==========
/**
 * @brief Logs the attendance of a student who scanned their barcode.
 * Student must be registered.
 * @param barcode The scanned barcode.
 * @return CheckInResult status.
 */
CheckInResult check_in(string barcode);

// ========== Main ==========
int main()
{
    // load the csv files
    load_class_list();
    load_registered();
    sort_registered();

    // get terminal input
    string line;
    while (cout << "> ", getline(cin, line))
    {
        line = trim(line);
        if (line.empty())
            continue;

        // handle barcode entry
        else if (is_barcode(line))
        {
            // check in the student
            if (current_mode == Mode::Attendance)
            {
                CheckInResult r = check_in(line);
                if (r == CheckInResult::Ok)
                {
                    RegisteredStudent *s = find_registered(line);
                    cout << "Checked in " << s->getFirst() << " " << s->getLast() << "\n";
                }
                else if (r == CheckInResult::NotRegistered)
                    cout << "Not Registered\n";
                else if (r == CheckInResult::SaveFailed)
                    cout << "Save Failed\n";
            }
            // register the student
            else if (current_mode == Mode::Registration)
            {
                if (search_registered(line))
                {
                    cout << "Already Registered\n";
                    continue;
                }
                else if (!capture())
                {
                    cout << "Capture Failed\n";
                    continue;
                }
                string first, last, banner;
                if (!compile_DalCard(&banner))
                {
                    cout << "Image Read Failed\n";
                    continue;
                }
                Student s(first, last, banner);
                RegResult r = register_student(s, line);
                if (r == RegResult::Ok)
                    cout << "Registered " << first << " " << last << "\n";
                else if (r == RegResult::NotInClassList)
                    cout << "Not in class list\n";
                else if (r == RegResult::SaveFailed)
                    cout << "Save Failed\n";
            }
            // wrong command
            else if (current_mode == Mode::Request)
            {
                cout << "Wrong Mode\n";
            }
            else
            {
                cout << "Unknown Command\n";
            }
        }

        // select mode
        else if (mode_selection(line))
            continue;

        // optional print attendance log
        else if (current_mode == Mode::Request && (line == "print" || line == "Print" || line == "p" || line == "P"))
        {
            // print attendance log
            if (!print_attendance())
                cout << "No attendance log for today\n";
        }

        // enter stop or end to quit the program
        else if (line == "stop" || line == "Stop" || line == "s" || line == "S" ||
                 line == "end" || line == "End" || line == "e" || line == "E")
            break;

        // unknown command
        else
            cout << "Unknown Command\n";
    }
}

// ========== Set Operating Mode ==========
bool mode_selection(string selection)
{
    if (selection == "Attendance" || selection == "A" || selection == "a" || selection == "attendance")
    {
        current_mode = Mode::Attendance;
        cout << "Mode -> Attendance\n";
        return true;
    }
    if (selection == "Registration" || selection == "R" || selection == "r" || selection == "registration")
    {
        current_mode = Mode::Registration;
        cout << "Mode -> Registration\n";
        return true;
    }
    if (selection == "Request" || selection == "Q" || selection == "q" || selection == "request")
    {
        current_mode = Mode::Request;
        cout << "Mode -> Request\n";
        return true;
    }
    return false;
}

// ========== Register Student ==========
RegResult register_student(Student s, string barcode)
{
    // WrongMode error check
    if (current_mode != Mode::Registration)
    {
        return RegResult::WrongMode;
    }
    // NotInClassList error check
    if (!search_class_list(s.getBanner()))
    {
        return RegResult::NotInClassList;
    }
    // AlreadyRegistered error check
    if (search_registered(barcode))
    {
        return RegResult::AlreadyRegistered;
    }

    // Append an entry to the registered.csv
    RegisteredStudent newReg(s, barcode);
    // Save and error check
    if (!save_registered(newReg))
    {
        return RegResult::SaveFailed;
    }
    // Successful registration
    registered_list.push_back(newReg);
    sort_registered();
    return RegResult::Ok;
}

// ========== Check-in Student ==========
CheckInResult check_in(string barcode)
{
    if (current_mode != Mode::Attendance)
    {
        return CheckInResult::WrongMode;
    }
    if (!is_barcode(barcode))
    {
        return CheckInResult::BadScan;
    }
    RegisteredStudent *s = find_registered(barcode);
    if (s == nullptr)
        return CheckInResult::NotRegistered;
    if (save_attendance(*s))
        return CheckInResult::Ok;
    return CheckInResult::SaveFailed;
}
