#pragma once
#include <string>
#include "globals.h"
#include "helpers.h"

using std::string;

/**
 * @brief Take one photo with the camera and save it.
 * @param path The path to the image.
 * @returns true if a photo was saved.
 */
bool capture(string path = CAPTURE_PATH);
/**
 * @brief Read the photo and extract the banner number.
 * The name comes from the class list, not the photo.
 * @param banner Saves banner number. If nullptr, returns false.
 * @param path The path to the image.
 * @return true if a banner number was found.
 */
bool compile_DalCard(string *banner, string path = CAPTURE_PATH);
