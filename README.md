# WWtBaMPS2tool

###### Tool for injecting custom questions into the game `Who Wants to be a Millionaire: Party Edition` for the PlayStation 2

## Getting started

- Build the executable and move it to your work directory of choice
- Create `/data/` directory in the work directory
    - Create sub-directories `/data/src/`, `/data/dst/` and `/data/questions/`
        - Extract your ISO image of the game into `/data/dst/` and clear any read-only flags from the directory recursively
        - Move the files `ARCHIVE.IMP` and `ARCHIVE.XML` from `/data/dst/` to `/data/src/`
        - Write your custom questions into numbered text files in `/data/questions/`
- Run the executable
    - If succesful, new `ARCHIVE.IMP` and `ARCHIVE.XML` files should have been created into `/data/dst/`
- Package `/data/dst/` into an ISO

## Writing custom questions

You need a total of 16 text file in your work directory, under `/data/questions/` named `1,2,3...15.txt` and `20.txt`\
The filename reflects the difficulty level of the questions in the file.\
The game uses difficulty levels for questions from 1 to 15 and 20.\
Levels 1 to 15 appear to be used in sequential order during a regular game, which includes 15 questions on the way to a million GBP.\
Level 20 questions most likely are used in some extra challenge mode.\
Each custom question file needs to include a minimum of 1 question each.

In the files, each question is defined on 7 lines, with an 8th line of arbitary text separating questions
- 1st line is the question
- 2nd line is the answer option A
- 3rd line is the answer option B
- 4th line is the answer option C
- 5th line is the answer option D
- 6th line is the letter of the correct answer
- 7th line is the letter for the answer option that should be left if the 50/50 lifeline is used on the question

You can check the included example question files.

The game contains 4339 questions, which was too many for me to come up with.\
However, some scripting in the game will cause a crash if questions are removed.\
This tool will replace all of the questions in the game's data based on the level of the question.

For example, for each level 1 question in the game's data, a custom level 1 question is chosen to replace it by a looping iteration of the questions defined in the file `1.txt` starting from the top.

## Other notes

This tool is not maintained actively.\
It is good enough for the purpose I made it for.

The customized ISO was tested with the [PCSX2](https://pcsx2.net/) emulator.\
I have not had a chance yet to test it on original hardware.

The included batch script is how I personally have ran the tool and [ImgBurn](https://www.imgburn.com/) to edit and package the customized ISO.\
Note that you need to have the [ImgBurn](https://www.imgburn.com/) executable in your `PATH` for this to work as-is.

This tool was tested with the Europe version of the game, but as long as the `ARCHIVE.XML` uses the same schema, it will probably work with other versions.

This tool includes no error messages etc. so be careful with the syntax of your question files.

This tool supports some special characters for the custom questions, such as nordic letters, but I have not done any extensive testing.\
In any case the game's typeface most likely does not support anything too complicated.

This tool was tested on Windows with [MinGW](https://www.mingw-w64.org) `make` and `g++` used for building it.\
The tool will probably work on Linux but I am too lazy to test.
