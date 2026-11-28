#include <iostream>
#include <vector>
#include <string>






//check sequence for word

//function below checks if a word is in a sequence, then returns the index of the first letter of where that word is in the sequence
//-1 if the word is not in that sequence
int check_sequence(const std::string& word, const std::string& sequence){


    //first check if the word size is less than or equal to the sequence, otherwise there is no point in going through the loop to check for the word
    if(word.size() <= sequence.size()){

        //loop through from 0 to sequence size + 1 minus the word size
        //i represents the starting point from where to check if the sequence contains the word within it
        //this is to prevent checking the w ord if the last character's index is out of the sequence range
        for(int i = 0; i < sequence.size() - word.size() + 1; i++){

            //bool that represents if the word has been found, assume true
            bool word_found = true;
            
            //inner loop iterates makes sure to go through each char in word and for the selection in the sequence to see if the word is inside it
            for(int j = 0; j < word.size(); j++){
                if(word[j] != sequence[i + j]){
                    //if any of the characters don't match the word is not within that selection
                    word_found = false;
                }
            }

            //if it passes through the selection and word_found is still 1, it means all the characters match for the selection starting at i, therefore the word is found at starting at index i
            if(word_found == true){
                return i;
            }
        }


    }

    //has gone through the entire sequence not finding the word, or word.size is greater than sequence.size
    return -1;
}











//get column

//function below get the corresponding column and stores it in a string to pass as the sequence for the check sequence function
//function get row not needed as it can be simply obtained using row = grid[row], unnecessary functional decomposition

std::string get_col(int col, const std::vector<std::string>& grid){

    //the output string
    std::string out;


    //outer loop going through each row of the grid
    for(int i = 0; i < grid.size(); i++){

        //push back the respective column of that current string into out
        out.push_back(grid[i][col]);
    }

    return out;
}








//function for finding words
//assumes a non-empty grid which the specification allows (assumes valid input)


void find_words(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
){
    //want to look through each row
    //which checks if a word is in that row
    //then want to look through each column
    //which checks if a word is in that column

    //same function can be used for checking if a word is within that sequence
    //requires a separate function that checks if a sequence contains that word

    //once word is found keep track of the sarting index of that word
    //then replace each char with in solution containing the '#' with those respective words using that starting index, depending on whether you are checking rows or columns
    

    
    //first empty the vector not_found and the solution grid
    not_found.clear();
    solution.clear();




    //to get the solution vector
    //create an empty solution grid which starts off with rows equal to the height of the grid of '#' equal to the width of the grid
    //this is so that words that are found in the grid will be put in the solution grid by replacing the respective '#', overwriting them
    //and the '#' which remain correspond to no words being found in those specific positions (unfound cells)

    //grid[0] is just used to find the length of a string in the grid, since grid[0] will always exist, used as the example
    //get the example string from the grid
    std::string example_string = grid[0];


    //string of '#' to be created

    std::string empty;

    //then create the string of '#'
    for(int i = 0; i < example_string.size(); i++){
        empty.push_back('#');
    }

    //then push back empty into the solution grid

    for(int i = 0; i < grid.size(); i++){
        solution.push_back(empty);
    }






    //to check if a word exists in the grid, then replace the elements of the solution with that word if it is found:


    //go through each word in words
    for(int i = 0; i < words.size(); i++){
    
        std::string word = words[i];
        //boolean found tracks if the word has been found for either the row or column, assume false
        bool found = false;


        //first checking if the word exists in each row

        for(int row = 0; row < grid.size(); row++){
            //temp string storing the row sequence to be checked with
            //not necessarily needed but used for readibility
            std::string row_sequence;
            //equal to the grid[row]
            row_sequence = grid[row];


            //starting index for the found word in that sequence
            int starting_index = check_sequence(word, row_sequence);


            //if the word has been found in the sequence
            //set found to true
            if(starting_index != -1){
                found = true;
                //then replace the respective '#'' in the solution grid with the characters of the found word
                for(int j = 0; j < word.size(); j++){
                    solution[row][starting_index+j] = word[j];
                }
            }

        }



        //if it wasn't found in rows, check for columns
        //that's why it checks if found is false
        //given the guidelines say that the word only has at most one occurence, if it is found in rows it will not be found in columns

        //grid[0] is just used to find the length of a string in the grid, since grid[0] will always exist, used as an example
        if (found == false){

            //indexing through each column
            for(int col = 0; col < grid[0].size(); col++){
            //temp string storing the column sequence to be checked with
            //not necessarily needed but used for readibility
            std::string col_sequence;
            //using the get_col function to get the column sequence
            col_sequence = get_col(col, grid);


            //starting index for the found word in that sequence
            int starting_index = check_sequence(word, col_sequence);


            //if the word has been found in the sequence
            //set found to true
            if(starting_index != -1){
                found = true;
                //then replace the respective '#'' in the solution grid with the characters of the found word
                for(int j = 0; j < word.size(); j++){
                    solution[starting_index+j][col] = word[j];
                }
            }

        }
        }


        //if found is still equal to false, then add the word to the not_found vector
        if (found == false){
            not_found.push_back(word);
        }

    }
}





int main(){



    //Test Case 1 from handout

    std::cout << "Test Case 1" << std::endl;

    std::vector<std::string> grid = {
        "xappleg",
        "dzeazkg",
        "zwazzbx",
        "dxnqzoy",
        "qyueytp",
        "pythtyg"
    };

    std::vector<std::string> words = {"peanut", "bot", "mango", "apple", "cinnamon"};
    std::vector<std::string> solution;
    std::vector<std::string> not_found;

    find_words(grid, words, solution, not_found); 

    std::vector<std::string> expected_solution = {
        "#apple#",
        "##e####",
        "##a##b#",
        "##n##o#",
        "##u##t#",
        "##t####"
    };

    std::vector<std::string> expected_not_found = {"mango", "cinnamon"};

    if( (solution == expected_solution) && (not_found == expected_not_found) ){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution.size(); i++){
        std::cout << solution[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl;
    }









    //Test Case 2 from handout example

    std::cout << "Test Case 2" << std::endl;


    grid = {
        "zapplexyzwxbotyz"
    };

    words = {"bot", "apple"};

    find_words(grid, words, solution, not_found); 

    expected_solution = {
        "#apple#####bot##"
    };

    expected_not_found = {};




    if( (solution == expected_solution) && (not_found == expected_not_found) ){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution.size(); i++){
        std::cout << solution[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl;
    }







    //Test Case 3
    //single column grid
    //tests the column search on its own

    std::cout << "Test Case 3" << std::endl;

    grid = {
        "a",
        "p",
        "p",
        "l",
        "e"
    };

    words = {"apple"};

    find_words(grid, words, solution, not_found);

    expected_solution = {
        "a",
        "p",
        "p",
        "l",
        "e"
    };

    expected_not_found = {};

    if( (solution == expected_solution) && (not_found == expected_not_found) ){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution.size(); i++){
        std::cout << solution[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl;
    }









    //Test Case 4
    //words ending at the last column and at the last row
    //tests that the bounds are correct at the edge of the grid

    std::cout << "Test Case 4" << std::endl;

    grid = {
        "abcd",
        "efgh",
        "ijkl"
    };

    words = {"jkl", "dhl"};

    find_words(grid, words, solution, not_found);

    expected_solution = {
        "###d",
        "###h",
        "#jkl"
    };

    expected_not_found = {};

    if( (solution == expected_solution) && (not_found == expected_not_found) ){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution.size(); i++){
        std::cout << solution[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl;
    }









    //Test Case 5
    //words exactly as long as a whole row and a whole column


    std::cout << "Test Case 5" << std::endl;

    grid = {
        "cat",
        "xyz",
        "dog"
    };

    words = {"cat", "cxd"};

    find_words(grid, words, solution, not_found);

    expected_solution = {
        "cat",
        "x##",
        "d##"
    };

    expected_not_found = {};

    if( (solution == expected_solution) && (not_found == expected_not_found) ){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution.size(); i++){
        std::cout << solution[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl;
    }









    //Test Case 6
    //empty list of words
    //tests that the solution is all '#' and not_found is empty when there is nothing to look for

    std::cout << "Test Case 6" << std::endl;

    grid = {
        "ab",
        "cd"
    };

    words = {};

    find_words(grid, words, solution, not_found);

    expected_solution = {
        "##",
        "##"
    };

    expected_not_found = {};

    if( (solution == expected_solution) && (not_found == expected_not_found) ){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution.size(); i++){
        std::cout << solution[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl;
    }









    //Test Case 7
    //no word is found, one of them longer than both the rows and the columns

    std::cout << "Test Case 7" << std::endl;

    grid = {
        "abc",
        "def"
    };

    words = {"xyz", "hello"};

    find_words(grid, words, solution, not_found);

    expected_solution = {
        "###",
        "###"
    };

    expected_not_found = {"xyz", "hello"};

    if( (solution == expected_solution) && (not_found == expected_not_found) ){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution.size(); i++){
        std::cout << solution[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl;
    }









    //Test Case 8
    //word longer than the rows but fitting in a column

    std::cout << "Test Case 8" << std::endl;

    grid = {
        "ab",
        "cd",
        "ef",
        "gh",
        "ij"
    };

    words = {"bdfhj"};

    find_words(grid, words, solution, not_found);

    expected_solution = {
        "#b",
        "#d",
        "#f",
        "#h",
        "#j"
    };

    expected_not_found = {};

    if( (solution == expected_solution) && (not_found == expected_not_found) ){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution.size(); i++){
        std::cout << solution[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl;
    }


}









    