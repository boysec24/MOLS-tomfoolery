#include <iostream>
#include <vector>
#include <algorithm>
#include <ranges>

using namespace std;
vector<int> getSquareA(int row, int col, int n){
    //SquareA = A at (r,c) = r+c mod n
    vector<int> squareA(n*n);

    for(int r = 0; r < n; r++){
        for(int c = 0; c < n; c++){
            squareA[r*n + c] = (r + c) % n;
        }
    }

    return squareA;

}

vector<int> getSquareB(int row, int col, int n){
    //SquareB = B at (r,c) = Ar+c mod n where a is any integer from 2 -> n-1
    vector<int> squareB(n*n);

    for(int r = 0; r < n; r++){
        for(int c = 0; c < n; c++){
            squareB[r*n + c] = (2*r + c) % n;
        }
    }

    return squareB;
}

vector<pair<int, int>> checkMOLS(vector<int> squareA, vector<int> squareB, int n){
    //Check if the two squares are MOLS
    vector<pair<int, int>> result;
    result.reserve(n*n); //reserve space for n*n pairs fixes issue with printing all zeros 
    for(auto&& [B, A] : views::zip(squareB, squareA)){//iterates over both squares simultaneously to create ordered pairs
        result.push_back({B, A});
    }

    return result;
}

bool isMOLS(vector<int> squareA, vector<int> squareB, int n){
    //Check if the two squares are MOLS
    vector<pair<int, int>> result;
    result.reserve(n*n);
    for(auto&& [B, A] : views::zip(squareB, squareA)){ 
        result.push_back({B, A});
    }

    sort(result.begin(), result.end()); //unique requires sorted input
    auto last = unique(result.begin(), result.end());
    return (last == result.end());
}


// create two partial squares of order N that are not critical but if completed to full squares will be MOLS with only one solution
vector<pair<int, int>> partialSquare(){ 
   
}

int main(){

    printf("Enter the order of the square (n): ");
    int n;
    scanf("%d", &n);

    vector<int> squareA = getSquareA(0, 0, n);
    vector<int> squareB = getSquareB(0, 0, n);

    printf("Square A:\n");
    for(int r = 0; r < n; r++){ 
        for(int c = 0; c < n; c++){
            printf("%d ", squareA[r*n + c]);
        }
        printf("\n");
    }   
    printf("Square B:\n");
    for(int r = 0; r < n; r++){
        for(int c = 0; c < n; c++){
            printf("%d ", squareB[r*n + c]);
        }
        printf("\n");
    }

    vector<pair<int, int>> molsResult = checkMOLS(squareA, squareB, n);
    printf("MOLS Result:\n");
    for(auto&& [B, A] : molsResult){
        printf("(%d, %d) ", B, A);
    }
    bool isMOLSResult = isMOLS(squareA, squareB, n);

    printf("Is MOLS: %s\n", isMOLSResult ? "Yes" : "No");
}