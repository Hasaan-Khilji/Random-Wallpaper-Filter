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
#include <algorithm>

#include "helpers.hpp"

using namespace std;
namespace fs = filesystem;
using FilterFn = function<void(int, int, Image &)>;

struct FilterInfo {
    string name;
    FilterFn fn;
};

void print_filters(const vector<char> &filter_keys, const unordered_map<char, FilterInfo> &filters)
{
    for (char key : filter_keys)
    {
        cout << "  " << key << " - " << filters.at(key).name << "\n";
    }
    cout << "\n";
}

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
    return fs::path(getenv("USERPROFILE")) / "Pictures";
}

// Helper: Pick a random supported image from Pictures
fs::path pick_random_image(const fs::path &dir, mt19937 &rng)
{
    vector<fs::path> candidates;
    for (const auto &entry : fs::directory_iterator(dir))
    {
        if (!entry.is_regular_file()) continue;

        string ext = entry.path().extension().string();
        transform(ext.begin(), ext.end(), ext.begin(), ::tolower);

        if (ext == ".jpg" || ext == ".jpeg" || ext == ".png" || ext == ".bmp")
        {
            candidates.push_back(entry.path());
        }
    }

    if (candidates.empty())
    {
        throw runtime_error("No supported images found in " + dir.string());
    }

    uniform_int_distribution<size_t> dist(0, candidates.size() - 1);
    return candidates[dist(rng)];
}

// Helper: Apply image as Windows desktop wallpaper
bool set_windows_wallpaper(const fs::path &bmp_path)
{
    wstring wide_path = fs::absolute(bmp_path).wstring();
    return SystemParametersInfoW(
        SPI_SETDESKWALLPAPER,
        0,
        const_cast<wchar_t *>(wide_path.c_str()),
        SPIF_UPDATEINIFILE | SPIF_SENDCHANGE
    ) != 0;
}

int main()
{
    // Filter registry
    const unordered_map<char, FilterInfo> filters = {
        {'b', {"Blur",         blur}},
        {'e', {"Edges",        edges}},
        {'g', {"Grayscale",    grayscale}},
        {'h', {"Flip Horizontal", fliph}},
        {'v', {"Flip Vertical",   flipv}},
        {'u', {"Mirror Up",    mirroru}},
        {'d', {"Mirror Down",  mirrord}},
        {'r', {"Mirror Right", mirrorr}},
        {'l', {"Mirror Left",  mirrorl}},
        {'n', {"No Filter",    nofilter}}
    };

    const vector<char> filter_keys = {'b', 'e', 'g', 'h', 'v', 'u', 'd', 'r', 'l', 'n'};

    random_device rd;
    mt19937 rng(rd());
    uniform_int_distribution<size_t> filter_dist(0, filter_keys.size() - 2); // Exclude 'n' from random selection

    fs::path input_path;
    vector<char> filter_queue;

    int path;
    cout << "CHOOSE:\n1)Custom Image\n2)Random Image\n0)Exit\n"
    choice_check(path, 0, 2);

    switch (path) {
        case 1:
            string file_path;
            cout << "Enter image path: ";
            cin >> file_path;
            input_path = file_path;
            break;
        case 2:
            input_path = pick_random_image(get_pictures_folder(), rng);
            break;
        case 0:
            return 1;
    }

    if (!fs::exists(input_path))
    {
        cerr << "File not found: " << input_path << '\n';
        return 2;
    }

    int filter;
    int n;
    cout << "CHOOSE:\n1)Apply Filters Yourself\n2)Random Filter\n0)Exit\n"
    choice_check(filter, 0, 2)
    cout << "Number of filters? ";
    while (!(cin >> n) || n <= 0) {
        cout << "Please enter a non-zero positive number: ";
        cin.clear();
        cin.ignore(__INT_MAX__, '\n');
    }
    
    switch (filter) {
        case 1:
            int filter_key_string;
            for (int i = 0; i < n; i++) {
                int ch;
                cout << "Choose your "<< i+1 << " filter:";
                print_filters(filter_keys, filters);
                cin >> ch;
                filter_key_string += ch;
                filter.queue.push_back(filter_keys[ch]);
            }
            for (char c : filter_key_string)
            {
                if (!filters.count(c))
                {
                    cerr << "Unknown filter flag: '" << c << '\n';
                    continue
                }
                filter_queue.push_back(c);
            }
            if (filter_queue.empty())
            {
                cerr << "No valid filters specified.\n";
                return 3;
            }
            break;
        case 2:
            size_t num_filters = uniform_int_distribution<size_t>(1, n)(rng);
            for (size_t i = 0; i < num_filters; ++i)
            {
                int rand = filter_dist(rng);
                if (find(filter_queue.begin(), filter_queue.end(), filter_keys[rand]) == filter_queue.end()) // Avoid duplicates
                {
                    filter_queue.push_back(filter_keys[rand]);
                }
            }
            break;
        case 0;
            return 1;
    // }

    // if (argc == 1)
    // {

    //     // Mode 1: Random image from Pictures + random filters
    //     input_path = pick_random_image(get_pictures_folder(), rng);
    //     size_t num_filters = uniform_int_distribution<size_t>(1, 4)(rng);
    //     for (size_t i = 0; i < num_filters; ++i)
    //     {
    //         int rand = filter_dist(rng);
    //         if (find(filter_queue.begin(), filter_queue.end(), filter_keys[rand]) == filter_queue.end()) // Avoid duplicates
    //         {
    //             filter_queue.push_back(filter_keys[rand]);
    //         }
    //     }
    // }
    // else if (argc == 2)
    // {
    //     if (string(argv[1]) == "-help")
    //     {
    //         print_help(cout, filter_keys, filters);
    //         return 0;
    //     }
    //     // Mode 2: Given image + random filters
    //     input_path = argv[1];
    //     size_t num_filters = uniform_int_distribution<size_t>(1, 4)(rng);
    //     for (size_t i = 0; i < num_filters; ++i)
    //     {
    //         int rand = filter_dist(rng);
    //         if (find(filter_queue.begin(), filter_queue.end(), filter_keys[rand]) == filter_queue.end()) // Avoid duplicates
    //         {
    //             filter_queue.push_back(filter_keys[rand]);
    //         }
    //     }
    // }
    // else if (argc == 3)
    // {
    //     // Mode 3: Given image + specified filter(s) (accepts "-gb" or "gb")
    //     input_path = argv[1];
    //     string flags = argv[2];
    //     for (char c : flags)
    //     {
    //         if (c == '-') continue;
    //         if (!filters.count(c))
    //         {
    //             cerr << "Unknown filter flag: '" << c << "'\n Run wallpaper.exe -help for usage instructions.\n\n";
    //             return 1;
    //         }
    //         filter_queue.push_back(c);
    //     }
    //     if (filter_queue.empty())
    //     {
    //         cerr << "No valid filters specified.\n Run wallpaper.exe -help for usage instructions.\n\n";
    //         return 1;
    //     }
    // }
    // else
    // {
    //     print_help(cerr, filter_keys, filters);
    //     return 1;
    // }

    // if (!fs::exists(input_path))
    // {
    //     cerr << "File not found: " << input_path << "\n\n" << "Run wallpaper.exe -help for usage instructions.\n\n";
    //     return 2;
    // }

        

    // 1. Load image (forces 3 channels: RGB, regardless of PNG alpha or grayscale JPG)
    int width = 0, height = 0, channels = 0;
    unsigned char *raw = stbi_load(input_path.string().c_str(), &width, &height, &channels, 3);
    if (!raw)
    {
        cerr << "Failed to decode image: " << stbi_failure_reason() << "\n";
        return 3;
    }

    // Copy raw flat buffer into 2D Image grid
    Image image(height, vector<Pixel>(width));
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
        filters.at(f).fn(height, width, image);
    }

    // 3. Flatten back into contiguous RGB buffer
    vector<unsigned char> out_buf(static_cast<size_t>(width) * height * 3);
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
        cerr << "Failed to write output wallpaper.\n";
        return 4;
    }

    // 5. Apply as Windows Wallpaper
    if (!set_windows_wallpaper(out_path))
    {
        cerr << "Failed to set Windows wallpaper.\n";
        return 5;
    }

    cout << "Applied wallpaper from: " << input_path.filename().string() << "\n";
    cout << "Applied filters: ";
    for (size_t i = 0; i < filter_queue.size(); ++i)
    {
        cout << filters.at(filter_queue[i]).name;
        if (i + 1 < filter_queue.size()) cout << ", ";
    }
    cout << "\n";

    return 0;
}