# Here comes the RANDOM WALLPAPER FILTER

This program is written in the C++ language and only works for Windows OS.<br>
The core of this program applies filters to images (and sets them as wallpaper). The supported file types are png, jpg, jpeg and bmp.<br>
Random Wallpaper Filter is written by my group members and me collaboratively, although they don't have GitHub so I'm unable to tag them here.

### Pre-Requisites
NONE!
If you download the executable file from releases, it should work out-of-the-box.

### Building from source
##### Pre-Requisite
For building from the source, you'll need to have at least the **C++ Build tools for Visual Studio**.<br>
You can download the installer from [here](https://visualstudio.microsoft.com/downloads/).
Scroll down to the "**All Downloads**" section and click the "**02 Tools for Visual Studio**". From the expanded menu, download the "**Build Tools for Visual Studio**".
This will download the installer. When it is downloaded, double click to open it. Then, from the pop-up, select "**Desktop Development with C++**" and install.
<br>
<br>
Once you have the pre-requisites, open your terminal and clone the repository:
```
git clone https://www.github.com/Hasaan-Khilj/Random-Wallpaper-Filter.git/
```
Once the repository is cloned, go to the folder and run the build.bat file.
<br><br>
**wallpaper.exe** will appear in the folder

### Usage/Functionality
This program can do 3 main functions based on the command line arguments:
- ##### No Command-Line Arguments (Just double clicking)
  The program will take a random image from the User's default Pictures folder and apply random filters to it before setting it as the user's desktop wallpaper.

- ##### Giving just an image to the program
  This can be achieved in to ways:
  - via command-line (.\wallpaper.exe "/path/to/image.png")
  - by dragging an image on top of the executable file and dropping it.
  <br>
  This applies random filters to the given image and sets that as the user's wallpaper
- ##### Giving an image and filter flags
  This can only be done through command-line
  ```
  .\wallpaper.exe "/path/to/my image.png" [flags]
  ```
  Example:
  ```
  .\wallpaper.exe "C:/Users/USER_NAME/Pictures/Luffy.jpg" -egbh
  ```
  This example takes an image called Luffy.jpg from the Pictures folder, applies Edges filter, Turns it to Grayscale, Adds Blur effect and Flips it Horizontally (and then sets it as wallpaper ofc).
  <br>
  You can add however many filters you want, however many times you want, and in whatever order you like! So play around with the filters as much as you can 😉.
  <br>
  The list of filter flags is given here:
  
  | Flags | Filters |
  | :---: | :--- |
  | n | No Filter |
  | b | Blur |
  | e | Edges |
  | g | Grayscale |
  | h | Flip Horizontally |
  | v | Flip Vertically |
  | u | Mirror Up |
  | d | Mirror Down |
  | r | Mirror Right |
  | l | Mirror Left |

### Please Support 🥹
Now I'm going to shamelessly beg for support.<br>
Please star this repository if you liked the project, it really matters a lot (I have no idea what it does).
<br>
Or you can buy me a coffee ☕: [03296797487](tel:+9232996797487) (easypaisa)
<br>
<img width="1080" height="1102" alt="image" src="https://github.com/user-attachments/assets/69bbe312-5d57-45ce-a8cd-9eca3d14e283" />
