# Flashcards

This is a simple terminal based spaced repition app made using **termbox2** and **C++**. 
I made this because I would usually use org drill, but its syntax is a bit hard to remember. My version has really easy syntax, and I'm eventually planning on making an
even _easier_ way of making these flashcards. But right now, it just has a drill mode, and not a writing mode.

## Usage

In a `flashcards.txt` file in the same directory as the executable itself, but your flashcards in the following syntax:

```
"flashcard side one" "flashcard side two"
"second flashcard" "flashcard 2 side 2"
```

It's pretty easy, just remember not to put new lines in in each one because it won't be able to detect that.  

When you first use the executable with `./flashcards` you will be greeted with a menu. Press **j** and **k** to do up and down, and then **enter** to accept one of the options.
Right now it only has _Start Drilling_ and _Quit_. So pretty easy.

In flashcard mode, you can press any button to open the flashcard, and then press **1**, **2**, or **3** based on how confident you feel about that card. (3 being the most confident).
Here's a table of the chances to pull a card from each level (think of them as a box of cards).

| Level | Chance |
|---|---|
|1| 70%|
|2|30%|
|3| never |


Keep in mind the order of the cards in each level never changes, the only random part is the box that is chosen from.   



