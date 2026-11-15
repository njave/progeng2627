#include <iostream>
#include <fstream>
#include <vector>

int main(){
    std::vector<std::string> outputs;

    std::ifstream infile_words;
    infile_words.open("words.txt");


    std::string temp_for_words;
    std::string temp_for_text;

    while(infile_words >> temp_for_words){
        outputs.push_back(temp_for_words);

        

        int count = 0;

        std::ifstream infile_text;
        infile_text.open("text.txt");

        while(infile_text >> temp_for_text){
            if(temp_for_words == temp_for_text){
                count += 1;
            }
        }

        infile_text.close();

        outputs.push_back(std::to_string(count));


    }

    //output

    std::ofstream outfile;
    outfile.open("output.txt");

    for(int i = 0; i < outputs.size(); i++){
        if(i%2 == 0){
            outfile << outputs[i] << ": ";

        }
        else{
            outfile << outputs[i] << std::endl;
        }
    }
}