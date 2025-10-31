#include<iostream>
using namespace std;

class Node
{
	public:
		int id;
		Node *next;
		Node *prev;
		
		Node(int patientId)
		{
			id = patientId;
			next = nullptr;
			prev = nullptr;
		}
};

class Patient
{
	public:
		int length;
		Node *head;
		Node *tail;
		
		Patient()
		{
			length = 0;
			head = nullptr;
			tail = nullptr;
		}
		
		void insertAtPosition(int pos, int id)
		{
			if(pos<1 || pos > length+1)
			{
				cout<<"Invalid position given"<<endl;
				return;
			}
			
			if(pos == 1)
			{
				insertAtBeginning(id);
			}
			else if(pos == length+1)
			{
				insertAtEnd(id);
			}
			
			else
			{
				Node *n = new Node(id);
				Node *curr = head;
				for(int i=1; i<pos-1; i++)
				{
					curr = curr->next;
				}
				n->next = curr->next;
				curr->next->prev = n;
				n->prev = curr;
				curr->next = n;
				length++;
			}
			
		}
		
		void insertAtBeginning(int id)
		{
			Node *n = new Node(id);
			if(head == nullptr)
			{
				head = tail = n;
			}
			else
			{
				n->next = head;
				head->prev = n;
				head = n;
			}
			length++;
		}
		
		void insertAtEnd(int id)
		{
			Node *n = new Node(id);
			if(head == nullptr)
			{
				head = tail = n;
			}
			else
			{
				tail->next = n;
				n->prev = tail;
				tail = n;
			}
			length++;
		}
		
		void deleteFromBeginning()
		{
			if (head == nullptr)
			{	
				cout << "List is Empty" << endl;
				return;
			}
			else if (head->next == nullptr)
			{
				delete head;
				head = nullptr;
				tail = nullptr;
			}
			else
			{
				Node* temp = head;
				head = head->next;
				head->prev = nullptr;
				delete temp;
			}
		}
		
		void displayForward()
		{
			Node* curr = head;
	
			if (curr == nullptr)
			{
				cout<<"List is Empty"<<endl;
				return;
			}
	
			while (curr != nullptr)
			{
				cout<<curr->id<< endl;
				curr = curr->next;
			}
		}
		
		void displayBackwards()
		{
			Node *curr = tail;
			if(tail == nullptr)
			{
				cout<<"The list is empty"<<endl;
				return;
			}
			
			while (curr != nullptr)
			{
				cout<<curr->id<<endl;
				curr = curr->prev;
			}
		}
		
		
		void DisplaySinglePatientId(Node* node) 
		{
			cout<<node->id<<endl;
		}
				
		~Patient()
		{
			if(head == nullptr)
			{
				cout<<"List is already empty"<<endl;
				return;
			}
			Node *curr = head;
			while(curr->next != nullptr)
			{
				Node *temp = curr;
				curr = curr->next;
				delete temp;
			}
		}
};


int main(){
	Patient *queue1 = new Patient;
	queue1->insertAtBeginning(321);
	queue1->insertAtPosition(2, 123);
	queue1->insertAtPosition(3, 2211);
	queue1->insertAtEnd(1122);
	
	cout<<"Displaying the list forward\n\n";
	queue1->displayForward();
	
	cout<<"\n\nDisplaying the list backwards"<<endl;
	queue1->displayBackwards();
	
	cout<<"\n\nDisplaying after removing a patient from beginning"<<endl;
	queue1->deleteFromBeginning();
	queue1->displayForward();
	
	cout<<"\n\nDisplaying pateint's id at head"<<endl;
	queue1->DisplaySinglePatientId(queue1->head);
	
	cout<<"\n\nDisplaying pateint's id at tail"<<endl;
	queue1->DisplaySinglePatientId(queue1->tail);
	
	delete queue1;
	
	return 0;
}
