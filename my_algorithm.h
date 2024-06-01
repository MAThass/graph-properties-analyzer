#pragma once
#include <iostream>

struct degreeIndex
{
    unsigned long long index;
    unsigned long long degree;
};

void qsort(unsigned long long* tab, unsigned long long size);
void qsort(degreeIndex* tab, unsigned long long size);

void msort(unsigned long long* tab, unsigned long long size); 
void msort(degreeIndex* tab, unsigned long long size);

unsigned long long max(unsigned long long* tab, unsigned long long size);

