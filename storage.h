#pragma once
#include "student.h"

/**
 * @brief Load class_list.csv into a vector array.
 * Tab-separated, in the order: banner first last.
 * Skips bad rows.
 */
void load_class_list();
/**
 * @brief Load registered.csv into a vector array.
 * Comma-separated, in the order: first,last,banner,barcode.
 * Skips bad rows and rows that use a banner number or barcode again.
 */
void load_registered();
/**
 * @brief Append another row in registered.csv.
 * @param s The student to save.
 * @return false if failed to append.
 */
bool save_registered(RegisteredStudent s);
/**
 * @brief Append a registered student to the attendance log.
 * Row format: banner, first last, YYYY-MM-DD HH:MM:SS
 * @param s The student to save.
 * @return false if failed to append.
 */
bool save_attendance(RegisteredStudent s);
/**
 * @brief Helper function to get the attendance file for the day
 * @returns The path to todays attendance log
 */
string attendance_file();
/**
 * @brief Prints attendance log
 * @return false if today's file does not exist
 */
bool print_attendance();