#pragma once
#include <string>

using std::string;

enum class Mode
{
    Attendance,
    Registration,
    Request
};
enum class RegResult
{
    WrongMode,
    BadScan,
    NotInClassList,
    AlreadyRegistered,
    BannerAlreadyRegistered,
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

extern Mode current_mode;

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
 * Banner number and barcode are 1 to 1, so both must be new.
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
