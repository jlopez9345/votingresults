
//
// Program Description: This program reads election results from a file,
// calculates the total votes, computes the percentage of votes each
// candidate received, and prints out the winner.
//
/////////////////////////////////////////////////////////////////////

#include<iostream>
#include<fstream>
#include<iomanip>
#include<string>
using namespace std;

int sumList(const int list[], int size);
int indexOfMax(const int list[], int size);
// This function gets the results from the file and returns them in the corresponding
void getElectionData(ifstream & iFile, string candidates[], int ballots[], int & count);
void printResults(const string candidates[], const int ballots[], int count, int totalBallots);
const int NUM_CANDIDATES = 10; // The maximum number of candidates

int main()
{
    ifstream inFile;
    string names[NUM_CANDIDATES];   // The names of the candidates
    int votes[NUM_CANDIDATES];       // The number of votes received by each candidate
    int totalVotes = 0;              // The total number of votes received by all candidates
    int max;                         // index of the candidate with the highest votes

    inFile.open("votingresults.txt");
    if (!inFile)
    {
        cout << "File not found!" << endl << endl;
        return 1;
    }

    

    int count = 0;  // To store the number of candidates processed

    // Gets the candidates' names and number of votes each received
    // Assume the user enters valid input 
    getElectionData(inFile, names, votes, count);

    // Calculates the total number of votes received by all candidates
    totalVotes = sumList(votes, count);

    // Prints each candidate's name, the number of votes she received,
    // and the percent of votes the candidate received
    
    printResults(names, votes, count, totalVotes);

    

    return 0;
}

//************************  Function definitions  *************************

// Returns the sum of the numbers in the given array
int sumList(const int list[], int size)
{
    int sum = 0;
    for (int i = 0; i < size; i++)
    {
        sum += list[i];  // Adds each vote count to sum
    }
    return sum;
}

// Returns the INDEX of the largest value in the given array.
int indexOfMax(const int list[], int size)
{
    int maxIndex = 0;  // Assume the first candidate has the highest votes
    for (int i = 1; i < size; i++)
    {
        if (list[i] > list[maxIndex])
        {
            maxIndex = i;  // Updates maxIndex if a higher vote count is found
        }
    }
    return maxIndex;
}

// Gets the names of the candidates and the votes they got from the file and returns
// them in the corresponding arrays. It also returns the number of rows in the file that
// were processed Makes sure it never goes over the array capacity when loading the data
// in the arrays
void getElectionData(ifstream & iFile, string candidates[], int ballots[], int & count)
{
    // Read candidates' names and votes from the file
    while (iFile >> candidates[count] >> ballots[count])
    {
        count++;  // Increment count after processing each candidate
        if (count == NUM_CANDIDATES)  // Stop if the maximum number of candidates is reached
            break;
    }
}

// Receives the candidates names and the quantity of votes they got, the number of elements
// in the arrays to be processed, and the total number of votes so they can be displayed as
// shown in the file with the problem statement
// Must call the indexOfMax function() to find the array index of the candidate with the
// largest number of votes
void printResults(const string candidates[], const int ballots[], int count, int totalBallots)
{
    cout << fixed << setprecision(2);  // Set the output format for percentages

    // Print titles for the columns: "Candidate", "NumVotes", and "% of Votes"
    cout << "Candidate" << setw(20) << "NumVotes" << setw(20) << "% of Votes" << endl;
    
    // Print each candidate's name, the number of votes they received, and their percentage
    for (int i = 0; i < count; i++)
    {
        double percentage = (static_cast<double>(ballots[i]) / totalBallots) * 100;
        cout << left << setw(20) << candidates[i]  // Print the candidate's name with formatting
             << setw(20) << ballots[i]            // Print the number of votes with formatting
             << setw(20) << percentage << "%" << endl;  // Print the percentage of votes
    }

    // Find and print the winner using indexOfMax() to get the index of the candidate with the most votes
    int winnerIndex = indexOfMax(ballots, count);
    cout << "\nWinner: " << candidates[winnerIndex] << " with " << ballots[winnerIndex] << " votes." << endl;
}
