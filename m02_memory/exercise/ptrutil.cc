// ptrutil.cc — TODOs.
#include "exercise/ptrutil.h"
#include <iterator>

namespace exercise {

	void Swap(int& a, int& b) {
		// TODO
		int temp = a;
		a = b;
		b = temp;
	}

	int& LargerOf(int& a, int& b) {
		return (a >= b) ? a : b;
	}

	int SumConst(const int* data, std::size_t n) {
		// TODO: loop and accumulate.
		int sum = 0;
		for (std::size_t i = 0; i < n; i++) {
			sum += data[i];
		}
		return sum;
	}

	void ScaleAll(int* data, std::size_t n, int factor) {
		for (std::size_t i = 0; i < n; i++) {
			data[i] *= factor;
		}
	}

}  // namespace exercise
