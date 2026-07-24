#include "Random.h"
#include <cstdlib> // for std::exit
#include <iostream>
#include <limits> // for std::numeric_limits

void lineIgnore()

{								//this ignores character upto max size of a varible until it sees '\n'
                                //while also ignoring the '\n' character
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}


bool clearFailedExtraction()
{
    while (true)
    {
        if (!std::cin)			//if the previous extraction failed
        {
            if (std::cin.eof())	//checking if user entered EOF character
            {
                std::cout << "Shuting down the program \n";
                std::exit(0);	//exit if EOF character detected
            }

            std::cin.clear();	//getting std::cin working again
            lineIgnore();		//remove the bad input

            return true;
        }

        return false;

    }
}


int getRandom(int x,int y)
{
    return Random::get(x, y);
}


int randomLimit()                            //random number generator
{   
    while (true)                             //loop till user enters valid input
    {
        int x{};
        std::cout << "Enter a random number: ";
        std::cin >> x;

        if (clearFailedExtraction())
        {
            std::cout << "Wrong Input,Try again! \n";
            continue;
        }
        lineIgnore();
        return x;

    }

}


int guesses()
{
    while (true)
    {
        int x{};
        std::cout << "Enter the number of guesses you want to have: \n";
        std::cin >> x;

        if (clearFailedExtraction())
        {
            std::cout << "Wrong Input,Try again! \n";
            continue;
        }
        lineIgnore();
        return x;
    }
}


int main()
{
    int a{ randomLimit() };                   //setting range of randomness
    int b{ randomLimit() };
    char again{'y'};                         //the play again (yes no) loop for user
    
    if (b < a)
    {
        int c{ b };
        b = a;
        a = c;
        std::cout << "Swapping the random range limit \n";
    }

    int tries{guesses()};

    while (again == 'y')
    {
        int z{ getRandom(a,b) };
        std::cout << "Let's play a game. I'm thinking of a number between " << a << " and " << b << " You have "<<tries<<" tries to guess what it is.\n";

        for (int i{ 1 } ; i <= tries ; ++i)                                //counting guesses upto tries variable
        {
            int guess{};
            std::cout << "Guess " << "#" << i << ": ";
            std::cin >> guess;

            if (guess < z)                                          //comparing guesses with user input
                std::cout << "Your guess is too low \n";

            else if (guess > z)
                std::cout << "Your guess is too high \n";

            else
            {
                std::cout << "Congratulations! You won the game! \n";
                break;
            }

            if (i == tries)
            {
                std::cout << "Sorry, you lose. The correct number was " << z<<'\n';
                break;
            }                                                         //here the guess variable gets +1
        }
        do
        {
            std::cout << "Would you like to play again (y/n)? \n";    
            std::cin >> again;                                                                                              
        } while (again != 'y' && again != 'n');                       //this condition makes user so they get out the loop unless they
                                                                      //type the correct input
    }
    std::cout << "Thank you for playing. \n";
}