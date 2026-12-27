#include <iostream>
#include <ctime>
#include <cstdlib>
#include <limits>

/*
Number Guessing Game

How the game works: you guess a number, the computer tells you higher or lower,
you must guess in 7 or less goes to win

Steps i'll take:

step 1: there will be a random number generated from 1-100 and stored.

step 2: the user will input their guess, the guess will be sanitised, if its a valid input, compared to the random number, if not, the user will be prompted to ask again.

step 3: depending if the number is higher or lower, the computer will respond too high or too low.

step 4: step 3 will loop until the user guesses the right number, and the amount of turns is tracked, wrong inputs wont be tracked as turns taken.

step 5: when the user guesses the right number, you will either be told win or lose based on how many turns it took for you to guess.

*/

const int maxGuesses = 7;
const int maxValue = 100;
const int minValue = 1;

int askForUserGuess();

int main() {
	
	int guessCounter = 0;
	int userGuess{};
	
	// Get a different number each time the program runs i assume because it uses the time as a seed
	srand(time(0));

	// Generate a random number between 1 and 100. * explaination at the bottom
	int secretNum = rand() % (maxValue - minValue + 1) + minValue;

	// keeps asking to input a number while the user hasn't guessed correctly
	do {
		userGuess = askForUserGuess();
		guessCounter++;

		if (userGuess < secretNum) {
			std::cout << "Too low!\n";
		}
		else if (userGuess > secretNum) {
			std::cout << "Too high!\n";
		}
		else {
			std::cout << "Wow good job! The number was " << secretNum << " and it took you " << guessCounter << " guesses, ";

			if (guessCounter <= maxGuesses) {
				std::cout << "you win!\n";
			}
			else
			{
				std::cout << "you lose!\n";
			}
		}
	}

	while (userGuess != secretNum);
}

int askForUserGuess() {
	int input{};

	std::cout << "Type your guess from " << minValue << "-" << maxValue << ", try to guess in " << maxGuesses << " or less goes: ";
	std::cin >> input;

	if (input > maxValue || input < minValue || std::cin.peek() != '\n') {
		std::cout << "Please input a valid number: \n";
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

		input = askForUserGuess();
	}

	return input;

}


//* this works because % gives the remainder, and by the time it gets to the range youve put in (100), it returns 0 and goes back around again, we add 1 so instead of being 0-99, its 1-100
// if we wanted to do 50-60, we would give the range first, 11, and then the offset/where we want it to start, 50. so it would be rand() % 11 + 50;
