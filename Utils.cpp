#include "Utils.h"

#include <filesystem>

bool WriteFileIfDifferent(const char* fileName, const char* data, size_t size)
{
    // If the file already exists and is the same as what we want to write, don't do anything
    {
        FILE* file = nullptr;
        fopen_s(&file, fileName, "rb");
        if (file)
        {
            fseek(file, 0, SEEK_END);
            if (ftell(file) == size)
            {
                fseek(file, 0, SEEK_SET);
                std::vector<char> fileData(size);
                fread(fileData.data(), 1, size, file);

                if (memcmp(fileData.data(), data, size) == 0)
                {
                    fclose(file);
                    return true;
                }
            }
            fclose(file);
        }
    }

    // Create any directories needed
    std::error_code ec;
    std::filesystem::create_directories(std::filesystem::path(fileName).remove_filename().generic_string().c_str(), ec);

    // write the data to disk
    FILE* file = nullptr;
    fopen_s(&file, fileName, "wb");
    if (!file)
        return false;

    fwrite(data, size, 1, file);
    fclose(file);
    return true;
}
