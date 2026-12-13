#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#include <windows.h>
#include <shlobj.h>

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <functional>
#include <iostream>
#include <random>
#include <string>
#include <unordered_map>
#include <vector>

#include "helpers.hpp"

namespace fs = std::filesystem;
using FilterFn = std::function<void(int, int, Image &)>;

// Helper: Locate the user's Windows Pictures folder reliably
fs::path get_pictures_folder()
{
    PWSTR path = nullptr;
    if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_Pictures, 0, nullptr, &path)))
    {
        fs::path result(path);
        CoTaskMemFree(path);
        return result;
    }
    return fs::path(std::getenv("USERPROFILE")) / "Pictures";
}

// Helper: Pick a random supported image from Pictures
fs::path pick_random_image(const fs::path &dir, std::mt19937 &rng)
{
    std::vector<fs::path> candidates;
    for (const auto &entry : fs::directory_iterator(dir))
    {
        if (!entry.is_regular_file()) continue;

        std::string ext = entry.path().extension().string();
        std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);

        if (ext == ".jpg" || ext == ".jpeg" || ext == ".png" || ext == ".bmp")
        {
            candidates.push_back(entry.path());
        }
    }

    if (candidates.empty())
    {
        throw std::runtime_error("No supported images found in " + dir.string());
    }

    std::uniform_int_distribution<size_t> dist(0, candidates.size() - 1);
    return candidates[dist(rng)];
}

// Helper: Apply image as Windows desktop wallpaper
bool set_windows_wallpaper(const fs::path &bmp_path)
{
    std::wstring wide_path = fs::absolute(bmp_path).wstring();
    return SystemParametersInfoW(
        SPI_SETDESKWALLPAPER,
        0,
        const_cast<wchar_t *>(wide_path.c_str()),
        SPIF_UPDATEINIFILE | SPIF_SENDCHANGE
    ) != 0;
}

int main(int argc, char *argv[])
{
    // Filter registry
    const std::unordered_map<char, FilterFn> filters = {
        {'b', blur},
        {'e', edges},
        {'g', grayscale},
        {'h', fliph},
        {'v', flipv},
        {'u', mirroru},
        {'d', mirrord},
        {'r', mirrorr},
        {'l', mirrorl},
        {'n', nofilter}
    };
    const std::vector<char> filter_keys = {'b', 'e', 'g', 'h', 'v', 'u', 'd', 'r', 'l', 'n'};

    std::random_device rd;
    std::mt19937 rng(rd());
    std::uniform_int_distribution<size_t> filter_dist(0, filter_keys.size() - 2); // Exclude 'n' from random selection

    fs::path input_path;
    std::vector<char> filter_queue;

    try
    {
        if (argc == 1)
        {
            // Mode 1: Random image from Pictures + random filters
            input_path = pick_random_image(get_pictures_folder(), rng);
            size_t num_filters = std::uniform_int_distribution<size_t>(1, 4)(rng);
            for (size_t i = 0; i < num_filters; ++i)
            {
                filter_queue.push_back(filter_keys[filter_dist(rng)]);
            }
        }
        else if (argc == 2)
        {
            if (std::string(argv[1]) == "-help")
            {
                std::cout << "Usage:\n"
                          << "  wallpaper.exe                     (random image + random filter)\n"
                          << "  wallpaper.exe <image>             (given image + random filter)\n"
                          << "  wallpaper.exe <image> <filters>   (e.g. wallpaper.exe pic.jpg -gb)\n"
                          << "  wallpaper.exe -help               (this help message)\n\n"
                          << "Supported filters:\n"
                          << "  g - Grayscale\n"
                          << "  b - Blur\n"
                          << "  e - Edges\n"
                          << "  h - Flip Horizontal\n"
                          << "  v - Flip Vertical\n"
                          << "  u - Mirror Up\n"
                          << "  d - Mirror Down\n"
                          << "  r - Mirror Right\n"
                          << "  l - Mirror Left\n"
                          << "  n - No Filter\n\n";
                return 0;
            }
            // Mode 2: Given image + random filters
            input_path = argv[1];
            size_t num_filters = std::uniform_int_distribution<size_t>(1, 4)(rng);
            for (size_t i = 0; i < num_filters; ++i)
            {
                filter_queue.push_back(filter_keys[filter_dist(rng)]);
            }
        }
        else if (argc == 3)
        {
            // Mode 3: Given image + specified filter(s) (accepts "-gb" or "gb")
            input_path = argv[1];
            std::string flags = argv[2];
            for (char c : flags)
            {
                if (c == '-') continue;
                if (!filters.count(c))
                {
                    std::cerr << "Unknown filter flag: '" << c << "'\n Run ./wallpaper.exe -help for usage instructions.\n\n";
                    return 1;
                }
                filter_queue.push_back(c);
            }
            if (filter_queue.empty())
            {
                std::cerr << "No valid filters specified.\n Run ./wallpaper.exe -help for usage instructions.\n\n";
                return 1;
            }
        }
        else
        {
            std::cerr << "Usage:\n"
                      << "  wallpaper.exe                     (random image + random filter)\n"
                      << "  wallpaper.exe <image>             (given image + random filter)\n"
                      << "  wallpaper.exe <image> <filters>   (e.g. wallpaper.exe pic.jpg -gb)\n"
                      << "  wallpaper.exe -help               (this help message)\n\n"
                      << "Supported filters:\n"
                      << "  g - Grayscale\n"
                      << "  b - Blur\n"
                      << "  e - Edges\n"
                      << "  h - Flip Horizontal\n"
                      << "  v - Flip Vertical\n"
                      << "  u - Mirror Up\n"
                      << "  d - Mirror Down\n"
                      << "  r - Mirror Right\n"
                      << "  l - Mirror Left\n"
                      << "  n - No Filter\n\n";
            return 1;
        }

        if (!fs::exists(input_path))
        {
            std::cerr << "File not found: " << input_path << "\n\n" << "Run ./wallpaper.exe -help for usage instructions.\n\n";
            return 2;
        }

        // 1. Load image (forces 3 channels: RGB, regardless of PNG alpha or grayscale JPG)
        int width = 0, height = 0, channels = 0;
        unsigned char *raw = stbi_load(input_path.string().c_str(), &width, &height, &channels, 3);
        if (!raw)
        {
            std::cerr << "Failed to decode image: " << stbi_failure_reason() << "\n";
            return 3;
        }

        // Copy raw flat buffer into 2D Image grid
        Image image(height, std::vector<Pixel>(width));
        for (int i = 0; i < height; i++)
        {
            for (int j = 0; j < width; j++)
            {
                size_t idx = (static_cast<size_t>(i) * width + j) * 3;
                image[i][j] = {raw[idx], raw[idx + 1], raw[idx + 2]};
            }
        }
        stbi_image_free(raw);

        // 2. Apply queued filters in exact order
        for (char f : filter_queue)
        {
            filters.at(f)(height, width, image);
        }

        // 3. Flatten back into contiguous RGB buffer
        std::vector<unsigned char> out_buf(static_cast<size_t>(width) * height * 3);
        for (int i = 0; i < height; i++)
        {
            for (int j = 0; j < width; j++)
            {
                size_t idx = (static_cast<size_t>(i) * width + j) * 3;
                out_buf[idx]     = image[i][j].r;
                out_buf[idx + 1] = image[i][j].g;
                out_buf[idx + 2] = image[i][j].b;
            }
        }

        // 4. Write lossless BMP to Windows Temp folder (fastest & zero compression artifacts)
        fs::path out_path = fs::temp_directory_path() / "filtered_wallpaper.bmp";
        if (!stbi_write_bmp(out_path.string().c_str(), width, height, 3, out_buf.data()))
        {
            std::cerr << "Failed to write output wallpaper.\n";
            return 4;
        }

        // 5. Apply as Windows Wallpaper
        if (!set_windows_wallpaper(out_path))
        {
            std::cerr << "Failed to set Windows wallpaper.\n";
            return 5;
        }

        std::cout << "Applied wallpaper from: " << input_path.filename().string() << "\n";
    }
    catch (const std::exception &e)
    {
        std::cerr << "Error: " << e.what() << "\n";
        return 6;
    }

    return 0;
}