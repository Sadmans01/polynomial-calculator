#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

struct LinkNode
{
    int coefficient;
    int power;
    LinkNode *n;
};

struct Polynomial
{
    LinkNode *head = new LinkNode();
    LinkNode *tail = new LinkNode();
    LinkNode *h = new LinkNode();
    LinkNode *t = new LinkNode();

    int size = 0;

    Polynomial(const string s)
    {
        this->head->n = nullptr;
        int temp = 0;
        string value;
        bool neg = false;   // checks if the current value is negative
        bool coeff = false; // checks if the current value has a coefficient
        bool vari = false;  // checks if the current value is a variable or not
        bool exp = false;   // checks if the current value has an exponent
        string numeric;     // stores the numbers
        int c = 0;          // used for holding the values of the coefficient before being added
        int pow = 0;        // used for holding the values of the exponent before being added

        for (int i = 0; i < s.length(); i++)
        {
            if (s[i] == '+' || s[i] == '-')
            {
                if (i != 0)
                {
                    for (int m = temp; m < i; m++)
                    {
                        value += s[m];
                    }
                    temp = i;
                    for (int n = 0; n < value.length(); n++)
                    {
                        if (value[n] == '-')
                        {
                            neg = true;
                        }
                        if (isdigit(value[n]) && vari == false)
                        {
                            coeff = true;
                            if (vari == false)
                            {
                                numeric += value[n];
                            }
                        }
                        if (value[n] == 'x')
                        {
                            vari = true;
                        }
                        if (value[n] == '^')
                        {
                            exp = true;
                        }
                    }

                    if (neg == true)
                    {
                        if (coeff == true)
                        {
                            c = stoi(numeric) * -1; // stoi takes string and returns integer
                        }
                        else
                        {
                            c = -1;
                        }
                    }
                    else
                    {
                        if (coeff == true)
                        {
                            c = stoi(numeric);
                        }
                        else
                        {
                            c = 1;
                        }
                    }

                    if (vari == false)
                    {
                        pow = 0;
                    }
                    else
                    {
                        if (exp == false)
                        {
                            pow = 1;
                        }
                        else
                        {
                            string tExp; // stores the exponent after encountering '^'
                            tExp += value[value.length() - 1];
                            pow = stoi(tExp);
                        }
                    }
                    addNode(c, pow);
                    value = numeric = "";
                    c = 0, pow = 0;
                    vari = coeff = neg = exp = false;
                }
            }
        }

        value = "";
        for (int m = temp; m < s.length(); m++)
        {
            value += s[m];
        }
        for (int n = 0; n < value.length(); n++)
        {
            if (value[n] == '-')
            {
                neg = true;
            }
            if (isdigit(value[n]) && vari == false)
            {
                coeff = true;
                if (vari == false)
                {
                    numeric += value[n];
                }
            }
            if (value[n] == 'x')
            {
                vari = true;
            }
            if (value[n] == '^')
            {
                exp = true;
            }
        }
        if (neg == true)
        {
            if (coeff == true)
            {
                c = stoi(numeric) * -1;
            }
            else
            {
                c = -1;
            }
        }
        else
        {
            if (coeff == true)
            {
                c = stoi(numeric);
            }
            else
            {
                c = 1;
            }
        }
        if (vari == false)
        {
            pow = 0;
        }
        else
        {
            if (exp == false)
            {
                pow = 1;
            }
            else
            {
                string tExp;
                tExp += value[value.length() - 1];
                pow = stoi(tExp);
            }
        }
        addNode(c, pow);
    }

    void addNode(int c, int power)
    {
        size++;
        LinkNode *node = new LinkNode();
        node->coefficient = c;
        node->power = power;

        // checks if the list is empty
        if (this->head->n == nullptr)
        {
            // sets the node as the head and tail of the list
            this->head->n = node;
            this->tail = node;
        }
        else
        {
            // adds the node to the end of the list and updates the tail pointer
            this->tail->n = node;
            this->tail = node;
        }
        node->n = nullptr;
    }

    // adds a new value to the polynomial in the canonical form
    void addCanonNode(int c, int power)
    {
        LinkNode *node = new LinkNode();
        node->coefficient = c;
        node->power = power;
        if (this->t->power == node->power)
        {
            this->t->coefficient += node->coefficient;
            if (this->t->coefficient == 0)
            {
                this->t->power = 0;
            }
        }
        else
        {
            if (this->h->n == nullptr)
            {
                this->h->n = node;
                this->t = node;
            }
            else
            {
                this->t->n = node;
                this->t = node;
            }
            node->n = nullptr;
        }
    }

    // returns a string representation of the polynomial
    string printPolynomial()
    {
        LinkNode *current = head->n;
        bool firstPlace = true;
        string print = "";
        while (current != nullptr)
        {
            if (firstPlace != true && current->coefficient > 0)
            {
                print += '+';
            }

            if (current->coefficient < 0)
            {
                print += to_string(current->coefficient);
            }
            if (current->coefficient == 1 && current->power == 0)
            {
                print += to_string(current->coefficient);
            }
            if (current->coefficient > 1)
            {
                print += to_string(current->coefficient);
            }
            if (current->power != 0)
            {
                print += 'x';
            }
            if (current->power > 1)
            {
                print += '^';
                print += to_string(current->power);
            }
            current = current->n;
            firstPlace = false;
        }
        return print;
    }

    // converts the current polynomial into a string representation in canonical form.
    string printCanon()
    {
        LinkNode *index = h->n;
        bool firstPlace = true;
        string printCanon = "";
        while (index != nullptr)
        {
            if (firstPlace != true && index->coefficient > 0)
            {
                printCanon += '+';
            }
            if (index->coefficient < 0)
            {
                printCanon += to_string(index->coefficient);
            }
            if (index->coefficient == 1 && index->power == 0)
            {
                printCanon += to_string(index->coefficient);
            }
            if (index->coefficient > 1)
            {
                printCanon += to_string(index->coefficient);
            }
            if (index->power != 0)
            {
                printCanon += 'x';
            }
            if (index->power > 1)
            {
                printCanon += '^';
                printCanon += to_string(index->power);
            }
            index = index->n;
            firstPlace = false;
        }
        return printCanon;
    }

    // removes a value from the polynomial
    void removeValue(int s)
    {
        size--;
        LinkNode *index = head;
        if (index->n == nullptr)
        {
            cout << "Error: List does not contain anything!";
        }
        for (int i = 0; i < s - 1; i++)
        {
            index = index->n;
        }
        if (index->n->n == nullptr)
        {
            index->n = nullptr;
        }
        else
        {
            index->n = index->n->n;
        }
    }

    int getSize()
    {
        return size;
    }

    //  modifies and converts the polynomial into canonical form
    void canonize()
    {
        int capacity = getSize();
        int s;
        int place;
        for (int i = 0; i < capacity; i++)
        {
            LinkNode *can = head->n;
            LinkNode *index = head->n;
            s = 0;
            place = 0;
            while (index != nullptr)
            {
                s++;
                if (can->power < index->power)
                {
                    can = index;
                    place = s;
                }
                index = index->n;
            }
            removeValue(place);
            addCanonNode(can->coefficient, can->power);
        }
    }

    void polySum(Polynomial s)
    {
        LinkNode *index = s.head->n;
        while (index != nullptr)
        {
            addNode(index->coefficient, index->power);
            index = index->n;
        }
    }

    void polySubtract(Polynomial s)
    {
        LinkNode *index = s.head->n;
        while (index != nullptr)
        {
            addNode(index->coefficient * -1, index->power);
            index = index->n;
        }
    }

    void polyProduct(Polynomial s)
    {
        int capacity = getSize();

        LinkNode *prod = head->n;

        for (int i = 0; i < capacity; i++)
        {
            LinkNode *index = s.head->n;

            while (index != nullptr)
            {
                addNode(index->coefficient * prod->coefficient, index->power + prod->power);
                index = index->n;
            }

            prod = prod->n;
        }

        for (int i = capacity; i > 0; i--)
        {
            removeValue(i);
        }
    }
};

int main()
{
    ifstream inputFile("input.txt");
    string x, y;
    if (inputFile.is_open())
    {
        getline(inputFile, x);
        getline(inputFile, y);
        inputFile.close();
    }
    else
    {
        cout << "Error: Input file could not be opened!" << endl;
    }

    ofstream myFile;
    myFile.open("output.txt");
    Polynomial p1(x);
    Polynomial m1(y);

    myFile << "The polynomial: " << endl << x << endl << endl;
    p1.printPolynomial();
    p1.canonize();
    myFile << "The canonical form: " << endl << p1.printCanon() << endl << endl;

    string a = x;
    Polynomial p2(a);
    p2.polySum(m1);
    p2.canonize();

    myFile << "The sum: " << endl << p2.printCanon() << endl << endl;

    string b = x;
    Polynomial p3(b);
    p3.polySubtract(m1);
    p3.canonize();
    myFile << "The difference: " << endl << p3.printCanon() << endl << endl;

    string c = x;
    Polynomial p4(c);
    p4.polyProduct(m1);
    p4.canonize();
    myFile << "The product: " << endl << p4.printCanon() << endl << endl;

    return 0;
}
