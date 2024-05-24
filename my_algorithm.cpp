#include "my_algorithm.h"

unsigned long long partition(unsigned long long* tab, unsigned long long left_border, unsigned long long right_border)
{
	unsigned long long pivot = tab[left_border];
	while (true)
	{
		while (tab[left_border] < pivot)
		{
			left_border += 1;
		}
		while (tab[right_border] > pivot)
		{
			right_border -= 1;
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
		left_border += 1;
		right_border -= 1;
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

void sort(unsigned long long* tab, unsigned long long size)
{
	quick_sort(tab, 0, size-1);
}