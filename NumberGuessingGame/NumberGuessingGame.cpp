#include <iostream>
#include <ctime>
#include <cstdlib>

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

int askForUserGuess(int userGuess, int guessCounter);


int main() {
	
	int guessCounter = 0;
	bool hasGuessed = false;
	int userGuess{};
	// Get a different number each time the program runs i assume because it uses the time as a seed
	srand(time(0));

	// Generate a random number between 1 and 100. * explaination at the bottom
	int randomNum = rand() % 100 + 1;

	// keeps asking to input a number while the user hasn't guessed correctly
	do {

		userGuess = askForUserGuess(userGuess, guessCounter);

		guessCounter++;

		if (userGuess < randomNum) {
			std::cout << "Too low!\n";
		}
		else if (userGuess > randomNum) {
			std::cout << "Too high!\n";
		}
		else if (userGuess == randomNum && guessCounter <= 7) {
			hasGuessed = true;
			std::cout << "Wow good job! The number was " << randomNum << " and it took you " << guessCounter << " guesses, you win!\n";
		}
		else if (userGuess == randomNum){
			hasGuessed = true;
			std::cout << "Wow good job! The number was " << randomNum << " but it took you " << guessCounter << " guesses, you lose!\n";
		}

	}



	while (!hasGuessed);

}

int askForUserGuess(int userGuess, int guessCounter) {
	std::cout << "Type your guess from 1-100, try to guess in 7 or less goes: ";
	std::cin >> userGuess;

	if (userGuess > 100 || userGuess < 1 || std::cin.peek() != '\n') {
		std::cout << "Please input a valid number: \n";
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

		userGuess = askForUserGuess(userGuess, guessCounter);
	}

	return userGuess;

}


//* this works because % gives the remainder, and by the time it gets to the range youve put in (100), it returns 0 and goes back around again, we add 1 so instead of being 0-99, its 1-100
// if we wanted to do 50-60, we would give the range first, 11, and then the offset/where we want it to start, 50. so it would be rand() % 11 + 50;
