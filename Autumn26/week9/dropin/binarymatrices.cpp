#include <iostream>
#include <vector>

//function that sets a vector of integers representing a binary
//number to its next one in sequence
void next_binary(std::vector<int>& vin){
    for(int i = 0; i < vin.size(); i++){
        if (vin[vin.size()-i-1] == 0){
            vin[vin.size()-i-1] = 1;
            break;
        }

        else{
            vin[vin.size()-i-1] = 0;
        }

    }
}

bool rows_in_order(std::vector<std::vector<int>>& matrix, int& row){
    std::vector<int> current_row = matrix[0];
    for(int i = 0; i < matrix.size(); i++){
        if(matrix[i] != current_row){
            row = i;
            return false;
        }
        else{
            next_binary(current_row);
        }
    }
    return true;
}




int largest_gap(const std::vector<std::vector<int>>& matrix){

    int largest_gap = 0;
    int gap = 0;


    std::vector<int> current_row = matrix[0];
    for(int i = 0; i < matrix.size(); i++){
        if(matrix[i] != current_row){
            gap += 1;

        }
        else{
            if(gap > largest_gap){
                largest_gap = gap;
            }
            next_binary(current_row);
            
            gap = 0;
        }
    }

    return largest_gap;

}



int main() {
    std::vector<std::vector<int>> matrix = {
        {0, 0, 0, 1, 0},
        {0, 0, 0, 1, 1},
        {0, 0, 1, 1, 0},
        {0, 0, 1, 1, 1},
        {0, 1, 0, 1, 1},
        {0, 1, 1, 0, 0}
    };

    int gap = largest_gap(matrix);

    std::cout << "Largest gap: " << gap << std::endl;

    return 0;
}