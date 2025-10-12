# **The Final Algorithm**

This project combines a tower defense game with DSA and makes use of its concepts fully.

> With great **power** comes great **power**.

## Steps on how to build and run this

1. Download SDL (SDL3-x64-2025-10-05.zip) from [here](https://github.com/mmozeiko/build-sdl3/releases/tag/2025-10-05)

2. Download this repo.

3. Now follow the steps of [this video](https://youtu.be/UQhUFhvfzz4?si=PR5Y8V7jr3_3GXrI).

4. Now, VERY IMPORTANT STEP: You have to do the same above process for the sub-libraries of SDL (SDL3_mixer and SDL3_ttf)

    1. Right-click on the project in Visual Studio. go to Properties -> Linker -> Input and add `SDL3_mixer.lib and SDL3_ttf.lib` just like how you added `SDL3.lib`. These files are located in the SDL3 library you downloaded in Step 1, inside the `lib` folder.

    2. Run project in VS through F5 (You will get an error). Now in the root of your project (where your .sln file is), go to "x64/Debug". This is where your .exe is.

    3. Copy paste the `SDL3_mixer.dll and SDL3_ttf.dll` in this folder. These files are located in the SDL3 library you downloaded in Step 1, inside the `bin` folder.

5. Now run the project through F5. If it doesn't run, you are a retard.
