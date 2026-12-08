#include<iostream>

int main(){
    std::cin.tie(0) ; std::cout.tie(0);

    //... create pointer
        int *a = new int(100) ; // ... heap memory

        std::cout << "VALUE IS : " << *a << '\n'; // value of the pointer
        std::cout << "ADRESS IS : " << &a << '\n';

        delete a; // ... in heap memory - do not have destructor -> delete manually

    //... create 

        int *arr = new int[4]; //.. a list of adjcent address - ex : array of 4 int -> a contigious array with 4 memory cell- each cell take 4 byte
        std::cout << *arr << '\n';

        //... intially , automatically point to 0 index
        for(int i = 0; i < 4; ++i) *(arr + i) = i;

        for(int i = 0; i < 4; ++i) std::cout << *(arr + i) << ' '; std::cout << '\n';

        int *brr = arr; // make a pointer point to the memory cell which arr is pointing -> every change in b make an impact on array a

        *brr = 1;
        for(int i = 0; i < 4; ++i) std::cout << *(arr + i) << ' '; std::cout << '\n'; 

        //... move to another index not 0
        brr = &arr[2]; //... move to base 2
        *brr = 4;
        for(int i = 0; i < 4; ++i) std::cout << *(arr + i) << ' '; std::cout << '\n';
        
}