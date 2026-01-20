#pragma once
#include <string>
namespace Clist {


	template<typename T>
	class element {
	public:
		T data;
		element* next_ptr = NULL;

		
	};

	template<typename T>
	class List
	{
	private:
		element<T>* iterator = NULL;
		element<T>* first_el = NULL;


		element<T>* alloc_memory(T data) {
			element<T>* elem = new element<T>;
			(*elem).data = data;
			return elem;
		}

		void clear_memory(element<T>* element) {
			if (element != NULL) {
				delete element;
			}
		}

		void clear_all_memory(element<T>* element) {
			if (element != NULL) {
				clear_all_memory((*element).next_ptr);
				delete element;
			}

		}


	public:

		List() {

		};

		List(const List& other_list) {
			clear_all_memory(first_el);
			element<T>* ptr = other_list.first_el;
			int i = 0;
			while (ptr != NULL) {
				other_list.mov(i);
				ptr = other_list.get();
				add(i, (*ptr).data);
				++i;
			}
		}

		~List() {
			clear_all_memory(first_el);
		}

		List& operator = (const List& other_list) {

			clear_all_memory(first_el);
			element<T>* ptr = other_list.first_el;
			int i = 0;
			while (ptr != NULL) {
				other_list.mov(i);
				ptr = other_list.get();
				add(i, (*ptr).data);
				++i;
			}
			return *this;
		}

		void mov(int n) {
			element<T> elem;
			element<T>* ptr = NULL;
			if (n >= 0)
				ptr = first_el;

			for (int i = 0; i < n; ++i) {
				if (ptr == NULL) {
					//ptr = &elem;
					break;
				}
				elem = *ptr;
				ptr = elem.next_ptr;
			}
			iterator = ptr;
		};

		element<T>* get() {
			return iterator;
		};

		void add(int n, T data) {
			mov(n - 1);
			element<T>* prev_el = get();

			mov(n);
			element<T>* next_el = get();

			element<T>* new_el = alloc_memory(data);
			if (prev_el != NULL) {
				(*prev_el).next_ptr = new_el;
			}

			if (next_el != NULL) {
				if (n == 0) {
					first_el = new_el;
				}
				(*new_el).next_ptr = next_el;
			}

			if (prev_el == NULL && next_el == NULL) {
				if (n == 0) {
					first_el = new_el;
				}
				else {
					// error
				}
			}


			(*new_el).data = data;
		};

		void push_back(T data) {
			element<T>* tmp = NULL;
			element<T>* ptr = first_el;

			while (ptr != NULL) {
				tmp = ptr;
				ptr = (*tmp).next_ptr;
			}
			iterator = tmp;

			element<T>* prev_el = get();
			element<T>* new_el = alloc_memory(data);

			if (prev_el != NULL) {
				(*prev_el).next_ptr = new_el;
			}

			if (prev_el == NULL) {
				if (first_el == NULL) {
					first_el = new_el;
				}
				else {
					// error
				}
			}
			(*new_el).data = data;
		}

		void del(int n) {
			mov(n);
			if (get() != NULL) {
				element<T>* del_el = get();


				mov(n - 1);

				element<T>* prev_el = get();
				mov(n + 1);
				element<T>* next_el = get();
				clear_memory(del_el);
				if (prev_el == NULL && next_el != NULL) {
					first_el = next_el;
				}
				else if (next_el == NULL && prev_el != NULL) {
					(*prev_el).next_ptr = NULL;
				}
				else if (next_el == NULL && prev_el == NULL) {
					first_el = NULL;
				}
				else {
					(*prev_el).next_ptr = next_el;
				}

			}
		};

		int size() {
			element<T>* tmp = NULL;
			element<T>* ptr = first_el;
			int i = 0;

			while (ptr != NULL) {
				tmp = ptr;
				ptr = (*tmp).next_ptr;
				++i;
			}
			return i;
		}

	};
}
