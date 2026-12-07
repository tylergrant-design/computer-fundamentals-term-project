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
 * The name comes from the class list.
 * @param banner The banner number read from the DalCard.
 * @param barcode The scanned barcode.
 * @return RegResult status.
 */
RegResult register_student(string banner, string barcode);

// ========== Check-in Student ==========
/**
 * @brief Logs the attendance of a student who scanned their barcode.
 * Student must be registered.
 * @param barcode The scanned barcode.
 * @return CheckInResult status.
 */
CheckInResult check_in(string barcode);

// ========== Help ==========
/**
 * @brief display's help in the terminal
 */
void display_help();

// ========== Main ==========
int main()
{
    // load the csv files
    load_class_list();
    load_registered();
    sort_registered();

    // introduction print
    cout << "DalCard Attendance: press h for help\n";

    // get terminal input
    string line;

    while (cout << "> ", getline(cin, line))
    {
        line = trim(line);
        if (line.empty())
            continue;

        // display help
        else if (line == "help" || line == "Help" || line == "h" || line == "H")
        {
            display_help();
        }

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
                    cout << "Checked in " << s->getFirst() << " " << s->getLast() << " (" << s->getBanner() << ")\n";
                    cout << "Saved to " << attendance_file() << "\n";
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
                cout << "Hold the DalCard in front of the camera, then press Enter\n";
                string wait;
                getline(cin, wait);
                cout << "Taking photo...\n";
                if (!capture())
                {
                    cout << "Capture Failed\n";
                    continue;
                }
                string banner;
                if (!compile_DalCard(&banner))
                {
                    cout << "Type the banner number: ";
                    getline(cin, banner);
                    banner = trim(banner);
                    if (!is_banner(banner))
                    {
                        cout << "Not a banner number\n";
                        continue;
                    }
                }
                RegResult r = register_student(banner, line);
                if (r == RegResult::Ok)
                {
                    RegisteredStudent *s = find_registered(line);
                    cout << "Registered " << s->getFirst() << " " << s->getLast() << " (" << s->getBanner() << ")\n";
                    cout << "Saved to data/registered.csv\n";
                }
                else if (r == RegResult::NotInClassList)
                    cout << "Not in class list (" << banner << ")\n";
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
RegResult register_student(string banner, string barcode)
{
    // WrongMode error check
    if (current_mode != Mode::Registration)
    {
        return RegResult::WrongMode;
    }
    // NotInClassList error check. The name comes from the class list.
    Student *s = find_class_list(banner);
    if (s == nullptr)
    {
        return RegResult::NotInClassList;
    }
    // AlreadyRegistered error check
    if (search_registered(barcode))
    {
        return RegResult::AlreadyRegistered;
    }

    // Append an entry to the registered.csv
    RegisteredStudent newReg(*s, barcode);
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

// ========== Help ==========
void display_help()
{
    cout << "Commands:\n"
         << "h | help                Prints the help table\n"
         << "a | attendance          Attendance mode: scan a barcode to check-in\n"
         << "r | registration        Registration mode: scan a barcode, then capture DalCard\n"
         << "q | request             Request mode: view today's attendance log with p\n"
         << "p | print               print today's attendance log (request mode only)\n"
         << "e | end | s | stop      quit the program\n";
    cout << "Current mode: ";
    if (current_mode == Mode::Attendance)
    {
        cout << "attendance mode\n";
    }
    else if (current_mode == Mode::Registration)
    {
        cout << "registration mode\n";
    }
    else if (current_mode == Mode::Request)
    {
        cout << "request mode\n";
    }
}
