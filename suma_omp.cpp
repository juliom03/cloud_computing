//#include "pch.h" // Comment this line because it does not work in Mac
#include <iostream>
#include <omp.h>

#define N 10000 // Total array size
#define chunk 1000 // Chunk size for parallel processing
#define mostrar 20 // Number of elements to display

void imprimeArreglo(float*d);

int main()
{
    std::cout << "Sumando Arreglos en Paralelo!\n";
    float a[N], b[N], c[N]; // Declare three arrays
    int i;

    // Initialize arrays a and b with values
    for (i = 0; i < N; i++) 
    {
        a[i] = i * 10;
        b[i] = (i + 3)*3.7;
    }
    int pedazos=chunk;

    // Parallel loop to add arrays a and b, storing result in c
    #pragma omp parallel for \
    shared(a,b,c,pedazos) private(i) \
    schedule(static,pedazos)
    for (i = 0; i < N; i++)
        c[i] = a[i] + b[i]; // Add corresponding elements

    // Print first elements of each array
    std::cout << "Imnprimiendo los primeros  " << mostrar << " valores del arreglo a: ";
    imprimeArreglo(a);
    std::cout << "\nImprimiendo los primeros  " << mostrar << " valores del arreglo b: ";
    imprimeArreglo(b);
    std::cout << "\nImprimiendo los primeros  " << mostrar << " valores del arreglo c: ";
    imprimeArreglo(c);
}

// Function to print the first 'mostrar' elements of an array
void imprimeArreglo(float*d)
{
    for (int x = 0; x < mostrar; x++)
        std::cout << d[x] << " - ";
    std::cout << std::endl; 
}