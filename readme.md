# C++ Name Generator

A simple C++ based name/word generator. Recognizes patterns in an input file and recreates them.

## Instructions for Build and Use

Steps to build and/or run the software:

1. Install a C++ compiler (On mac I use clang++, as it comes as part of the developer tools)
2. Compile the program, navigate to it's directory, and execute it.
3. Ensure that a csv-formatted text file containing training data is available (two have been included, but you are welcome to make your own of any size)

Instructions for using the software:

1. When prompted, provide the directory to the training data file (two have been included)
2. When the model finishes building, enter how long (in characters) you would like the output word to be.
3. To exit, enter any invalid value, such as text.

## Development Environment

To recreate the development environment, you need the following software and/or libraries with the specified versions:

* Apple clang version 15.0.0
* Visual Studio Code version 1.108.2

## Useful Websites to Learn More

I found these websites useful in developing this software:

* [w3schools](https://www.w3schools.com/cpp/)
* [youtube tutorial](https://www.youtube.com/playlist?list=PLGLfVvz_LVvQ9S8YSV0iDsuEU8v11yP9M)
* [C++ documentation](https://devdocs.io/cpp/)
* [chatGPT](https://chatgpt.com/)

## Future Work

The following items I plan to fix, improve, and/or add to this project in the future:

* [ ] Allow the user to choose how firmly the algorithm recreates patterns.
* [ ] Add the ability for the user to specify a starting "seed word"