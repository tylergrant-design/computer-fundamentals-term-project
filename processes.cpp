#include <iostream>
#include "processes.h"
#include "globals.h"
#include "helpers.h"
#include "storage.h"
using namespace std;

Mode current_mode = Mode::Attendance;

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
    // BadScan error check. An empty or bad barcode must not be saved.
    if (!is_barcode(barcode))
    {
        return RegResult::BadScan;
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
    // BannerAlreadyRegistered error check. Banner number and barcode are 1 to 1.
    if (find_registered_banner(banner) != nullptr)
    {
        return RegResult::BannerAlreadyRegistered;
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
