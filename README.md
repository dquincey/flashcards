# Flashcards

This is a simple terminal based spaced repition app made using **termbox2** and **C++**. 
I made this because I would usually use org drill, but its syntax is a bit hard to remember. My version has really easy syntax, and an (ok) editor for making the flashcards. 

<img width="2138" height="973" alt="image" src="https://github.com/user-attachments/assets/a96f32d5-6b7c-4624-9936-180e46f671b0" />

<img width="2138" height="973" alt="image" src="https://github.com/user-attachments/assets/0c2c7589-7210-4d21-af8f-fb47d8d1366a" />



## Usage

When you first use the executable with `./flashcards` you will be greeted with a menu. Press **j** and **k** to do up and down, and then **enter** to accept one of the options. (You can also press **espace** to exit to the main menu)
And for the latest release you can also shoose which file to select. 

In flashcard mode, you can press any button to open the flashcard, and then press **1**, **2**, or **3** based on how confident you feel about that card. (3 being the most confident).
Here's a table of the chances to pull a card from each level (think of them as a box of cards).

| Level | Chance |
|---|---|
|1| 65%|
|2|45%|
|3| never |

(on the previous version it's 70 and 30)

They all start on 2, and only exits when they are all on 3.

Keep in mind the order of the cards in each level never changes, the only random part is the box that is chosen from.   

_Just keep in mind this is only for the latest version. The first release only contains the flashcard reader (always read from `flashcards.txt` in the same directory as the executable instead of every `.txt` file). 
So there's no editor and and can only read from one file. Just the menu and drilling mode.

### File syntax
In a `.txt` file in a `~/Flashcards/` directory, put your flashcards in the following syntax:

```
"flashcard side one" "flashcard side two"
"second\n one a newline" "flashcard 2 side 2"
```
_use "\n" instead of an actual new line or else it won't work and don't use quotes `""` either_

**OR** you can use the built in editor (but you have to make the file yourself first).
### Editor
Press *tab* to switch which side you're editing
Press *shift-tab* to append it to the file you chose to edit.
<img width="2138" height="973" alt="image" src="https://github.com/user-attachments/assets/422b71e3-1a4e-4d0e-b524-62e0f2c093b3" />


## Installation
_This will only work with linux_

-    Press on the **flashcards** file in the current releases. It should go to your `~/Downloads` folder.
-    Open the terminal
-    Then you can run `cd ~/Downloads/` To get into the downloads
-    Run `chmod +x flashcards`

Please make sure you actually have some `.txt` files first!

You can now run it with `./flashcards`

Press **ctrl q** to exit (or just q on the earlier version).

