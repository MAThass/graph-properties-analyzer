#include "my_algorithm.h"

unsigned long long partition(unsigned long long* tab, unsigned long long left_border, unsigned long long right_border)
{
	unsigned long long pivot = tab[left_border];
	while (true)
	{
		while (tab[left_border] < pivot)
		{
			left_border++;
		}
		while (tab[right_border] > pivot)
		{
			right_border--;
		}
		if (left_border < right_border)
		{
			unsigned long long tmp = tab[left_border];
			tab[left_border] = tab[right_border];
			tab[right_border] = tmp;
		}
		else
		{
			return right_border;
		}
		left_border++;
		right_border--;
	}
}
unsigned long long partition(degreeIndex* tab, unsigned long long left_border, unsigned long long right_border)
{
	unsigned long long pivot = tab[left_border].degree;
	while (true)
	{
		while (tab[left_border].degree < pivot)
		{
			left_border++;
		}
		while (tab[right_border].degree > pivot)
		{
			right_border--;
		}
		if (left_border < right_border)
		{
			unsigned long long tmpD = tab[left_border].degree;
			unsigned long long tmpI = tab[left_border].index;
			tab[left_border].degree = tab[right_border].degree;
			tab[left_border].index = tab[right_border].index;
			tab[right_border].degree = tmpD;
			tab[right_border].index = tmpI;
		}
		else
		{
			return right_border;
		}
		left_border++;
		right_border--;
	}
}

void quick_sort(degreeIndex* tab, unsigned long long left_border, unsigned long long right_border)
{
	if (left_border < right_border)
	{
		unsigned long long tmp = partition(tab, left_border, right_border);
		quick_sort(tab, left_border, tmp);
		quick_sort(tab, tmp + 1, right_border);
	}
}
void quick_sort(unsigned long long* tab, unsigned long long left_border, unsigned long long right_border)
{
	if (left_border < right_border)
	{
		unsigned long long tmp = partition(tab, left_border, right_border);
		quick_sort(tab, left_border, tmp);
		quick_sort(tab, tmp + 1, right_border);
	}
}

void qsort(unsigned long long* tab, unsigned long long size)
{
	quick_sort(tab, 0, size-1);
}
void qsort(degreeIndex* tab, unsigned long long size)
{
	quick_sort(tab, 0, size - 1);
}
/*
quick sort was created based on the algorithm included in Dr. Manuszewski's presentation
*/




void merge(degreeIndex* tab, unsigned long long left, unsigned long long middle, unsigned long long right)
{
	unsigned long long size1 = middle - left + 1;
	unsigned long long size2 = right - middle;

	degreeIndex* tab1 = new degreeIndex[size1];
	degreeIndex* tab2 = new degreeIndex[size2];
	// Create tab1 ← tab[left..midle] and tab2 ← tab[mile+1..right]
	for (unsigned long long i = 0; i < size1; i++)
	{
		tab1[i] = tab[left + i];
	}
	for (unsigned long long j = 0; j < size2; j++)
	{
		tab2[j] = tab[middle + 1 + j];
	}


	unsigned long long count1 = 0;
	unsigned long long count2 = 0;


	while (count1 < size1 && count2 < size2)
	{
		//if (tab1[i].degree <= tab2[j].degree) 
		if (tab1[count1].degree < tab2[count2].degree)
		{
			tab[left++] = tab1[count1++];
		}
		else 
		{
			tab[left++] = tab2[count2++];
		}
	}

	// When we run out of elements in either tab1 or tab2,
    // pick up the remaining elements and put in tab[left..right]
	while (count1 < size1)
	{
		tab[left++] = tab1[count1++];
	}
	while (count2 < size2)
	{
		tab[left++] = tab2[count2++];
	}

	delete[] tab1;
	delete[] tab2;
 }

// Divide the array into two subarrays, sort them and merge them
void mergeSort(degreeIndex* tab, unsigned long long left, unsigned long long right)
{
	if (left < right) 
	{
		// middle is the point where the array is divided into two subarrays
		unsigned long long middle = left + (right - left) / 2;

		mergeSort(tab, left, middle);
		mergeSort(tab, middle + 1, right);

		// Merge the sorted subarrays
		merge(tab, left, middle, right);
	}
}
/*
marge sort was created based on the algorithm included on the page
https://www.programiz.com/dsa/merge-sort
*/


void msort(unsigned long long* tab, unsigned long long size)
{

}
void msort(degreeIndex* tab, unsigned long long size)
{
	mergeSort(tab, 0, size - 1);
}

unsigned long long max(unsigned long long* tab, unsigned long long size)
{
	unsigned long long maxi = 0;

	for (unsigned long long i = 0; i < size; i++)
	{
		if (tab[i] != UINT64_MAX && tab[i] > maxi) {
			maxi = tab[i];
		}
	}
	return maxi;
}
