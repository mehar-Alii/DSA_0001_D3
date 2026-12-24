#ifndef GL_03_H
#define GL_03_H

#include<iostream>
using namespace std;

class Node {
public:
	int data;
	Node* next;
	Node() {
		data = -1;
		next = nullptr;
	}
	Node(int d) {
		data = d;
		next = nullptr;
	}
};

class CircularLL {
	Node* head;
public:
	CircularLL() { head = nullptr; }
	bool isEmpty() { return head == nullptr; }
	int size() {
		if (isEmpty()) return 0;
		Node* current = head;
		int size = 0;
		do {
			size++;
			current = current->next;
		} while (current != head);
		return size;
	}
	void clear() {
		while (head != nullptr && head->next != head) {
			Node* temp = head->next;
			head->next = temp->next;
			delete temp;
		}
		delete head;
		head = nullptr;
	}
	~CircularLL() { clear(); }
	CircularLL(const CircularLL&) = delete;
	CircularLL& operator=(const CircularLL&) = delete;

	void createList(int people) {
		for (int i = people; i >0; i--) {
			insertAtFirst(i);
		}
	}
	void insertAtFirst(int num) {
		Node* nn = new Node(num);
		if (head == nullptr) {
			head = nn;
			nn->next = head;
			return;
		}
		Node* addressOfLastNode = nullptr;
		Node* current = head;
		while (current->next != head) {
			current = current->next;
		}
		addressOfLastNode = current;
		nn->next = head;
		head = nn;
		addressOfLastNode->next = head;
		return;
	}
	void startGame() {
		int people, start, skip;
		cout << "Enter total number of people: ";
		if (!(cin >> people)) return;
		cout << "Enter starting person number: ";
		if (!(cin >> start)) return;
		cout << "Enter how many to skip: ";
		if (!(cin >> skip)) return;
		if (people <= 0 || start < 1 || start > people || skip < 0) {
			cout << "Invalid input.\n";
			return;
		}
		clear();
		createList(people);
		cout << "Creating circle: ";
		display();
		cout << " -> (back to 1)\n\n--- Game Start ---\n";
		simulation(people, start, skip);
		clear();
	}
	void simulation(int people, int start, int skip) {
		if (isEmpty() || people != size() || start < 1 || start > people || skip < 0) return;
		Node* current = head;
		Node* previous = head;
		while (previous->next != head) {
			previous = previous->next;
		}
		while (current->data != start) {
			previous = current;
			current = current->next;
		}
		int round = 1;
		while (head->next != head) {
			cout << "Round " << round++ << ": Counting... ";
			for (int i = 0; i < skip; i++) {
				cout << current->data << " (skip) -> ";
				previous = current;
				current = current->next;
			}
			cout << current->data << " => Person " << current->data
			     << " is eliminated!\n";
			Node* temp = current;
			previous->next = current->next;
			if (current == head) head = current->next;
			current = current->next;
			delete temp;
			cout << "    Circle now: ";
			display(head, false);
			cout << "\n\n";
		}
		cout << "*** GAME OVER ***\n";
		cout << "*** SURVIVOR : Person " << head->data << " ***\n";
		cout << "============================\n";
	}
	void display() {
		if (isEmpty()) return;
		display(head);
	}
	void display(Node* current, bool arrows = true) {
		cout << current->data;
		if (current->next == head) return;
		cout << (arrows ? " -> " : " ");
		display(current->next, arrows);
	}
};

#endif // !GL_03_H
