# Tiny climbing game
## A "Getting Over It with Bennett Foddy" and "A Difficult Game About Climbing" inspired climbing game made with C and SDL3, sprites using Libresprite.

![Hero gif](climb_hero.webp)

# Try it out
Try an emscripten build [here](https://duckdood.github.io/terra/climb/)

# Building locally (tested with GCC on GNU/Linux)
Requires SDL3 (devel) to be installed.
```
git clone https://github.com/DuckDood/climbing-game.git
cd climbing-game
make
```
This should put an executable in the build/ directory.

# Credits
I didn't use much online information compared to my other projects, mostly the excellent [SDL3 wiki](https://wiki.libsdl.org/SDL3/FrontPage). I also used [Libresprite](https://libresprite.github.io/#!/) for most of the sprites in the game.

# AI use
None, except if I google something and the 30 word AI summary happens to provide useful information. I tried to keep this project as close to 0 on the 0RWX AI usage scale.


## A little bit of info
This project uses a physics engine I built a couple months ago, it doesn't really use any fancy features of it though, mostly just distance constraints and XPBD integration.  
It also has a tiny little level editor, which I used for making the only level in the game and I kept it in the game just for fun.
