#include <iostream>
#include <fstream>
#include <vector>

void translate(std::vector<std::string>& ad){
    std::ifstream infile_translate;
    infile_translate.open("realmeaning.txt");

    std::string temp;

    while(infile_translate >> temp){
        for(int i = 0; i < ad.size(); i++){
            if(temp == ad[i]){
                infile_translate >> temp;
                ad[i] = temp;
            }
        }
    }
}



int main(){
    std::vector<std::string> ad;
    std::ifstream infile_ad;
    infile_ad.open("advertisement.txt");



    std::string temp;
    while(infile_ad >> temp){
        ad.push_back(temp);        
    }

    translate(ad);

    //output

    std::ofstream outfile;
    outfile.open("translation.txt");
    for(int i = 0; i < ad.size(); i++){
        outfile << ad[i] << " ";
    }


}