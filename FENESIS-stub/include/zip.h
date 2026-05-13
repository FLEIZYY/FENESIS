#ifndef ZIP_H
#define ZIP_H

#include <string>
#include "miniz.h"

struct ZipArchive {
    mz_zip_archive zip;
};

bool create_archive(const std::string& archive_path, const std::string& username);

void add_folder_to_zip(mz_zip_archive& zip, const std::string& folder_name);

void add_screenshot_to_zip(mz_zip_archive& zip, const std::string& folder_name);

bool add_file_to_zip(mz_zip_archive& zip, const std::string& file_path, const std::string& zip_path);

bool add_directory_to_zip(mz_zip_archive& zip, const std::string& dir_path, const std::string& prefix_in_zip);

bool add_data_to_zip(mz_zip_archive& zip, const char* data, size_t data_size, const std::string& file_name_in_zip);

#endif