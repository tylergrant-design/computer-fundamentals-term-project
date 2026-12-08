// Tyler Grant B01097745
// Brady Buffet B01000126

#include <iostream>
#include <string>
#include "student.h"
#include "globals.h"
#include "helpers.h"
#include "storage.h"
#include "capture.h"
#include "processes.h"

using namespace std;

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
                    if (s != nullptr)
                        cout << "Checked in " << s->getFirst() << " " << s->getLast() << " (" << s->getBanner() << ")\n";
                    else
                        cout << "Checked in barcode " << line << "\n";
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
                    if (s != nullptr)
                        cout << "Registered " << s->getFirst() << " " << s->getLast() << " (" << s->getBanner() << ")\n";
                    else
                        cout << "Registered " << banner << "\n";
                    cout << "Saved to data/registered.csv\n";
                }
                else if (r == RegResult::BadScan)
                    cout << "Bad Scan\n";
                else if (r == RegResult::NotInClassList)
                    cout << "Not in class list (" << banner << ")\n";
                else if (r == RegResult::AlreadyRegistered)
                    cout << "Already Registered\n";
                else if (r == RegResult::BannerAlreadyRegistered)
                    cout << "Banner number already registered with a different barcode (" << banner << ")\n";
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
        else if (line == "print" || line == "Print" || line == "p" || line == "P")
        {
            // print is only for request mode
            if (current_mode != Mode::Request)
                cout << "Wrong Mode\n";
            // print attendance log
            else if (!print_attendance())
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
