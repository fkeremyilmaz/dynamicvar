#include <iostream>
#include <stdexcept>
#include <cmath>
#include <string>
#include <cctype>
#include <cstring>
#include <initializer_list>
#include <utility>
#include <new>
#include <cstdlib>
#include <cstddef>
#include <cstdint>

class var
{   
    public:

    // Friends
    friend var operator+ (const var&, const var&);
    friend var operator- (const var&, const var&);
    friend var operator* (const var&, const var&);
    friend var operator/ (const var&, const var&);
    friend var operator% (const var&, const var&);

    friend std::istream& operator>>(std::istream& stream, var& v);
    friend std::ostream& operator<<(std::ostream& stream, const var& v);

    //Variables

    std::size_t type; //   0 -> int   1 -> double   2 -> char   3 -> string  4... -> array

    union variables
    {
        long long int lli;
        double lf;
        char c;
        char* str;
        var* arr;
    };
    variables vars = {};
    
    // Constructors
    var()
    {
        this -> type = 0;
        this -> vars.lli = 0;
    }

    var(long long int lli)
    {
        this -> type = 0;
        this -> vars.lli = lli;
    }

    var(int i) : var(static_cast<long long>(i)) {}

    var(double lf)
    {
        this -> type = 1;
        this -> vars.lf = lf;
    }

    var(float f) : var(static_cast<double>(f)) {}

    var(char c)
    {
        this -> type = 2;
        this -> vars.c = c;
    }

    var(const char* str)
    {
        this -> type = 3;
        if(str == nullptr)
        {
            this -> vars.str = nullptr;
            return;
        }
        std::size_t size = std::strlen(str);
        this -> vars.str = (char*)malloc(size + 1);
        for(std::size_t i = 0; i <= size; ++i) this -> vars.str[i] = str[i];
    }

    var(std::initializer_list<var> list)
    {
        std::size_t size = list.size();
        this -> type = size + 4;
        this -> vars.arr = nullptr;
        if(size == 0) return;
        this -> vars.arr = (var*) malloc(size * sizeof(var));
        if(!this -> vars.arr) { this -> type = 4; return; }
        for(std::size_t i = 0; i < size; ++i)
        {
            const var& current = (*(list.begin()+i));
            new (&this->vars.arr[i]) var(current);
        }
    }

    // Copy constructor
    var(const var& v)
    {
        this -> type = v.type;
        //std::cout<<v.type<<'\n';
        switch(v.type)
        {
            case 0:
                this -> vars.lli = v.vars.lli;
                break;
            case 1:
                this -> vars.lf = v.vars.lf;
                break;
            case 2:
                this -> vars.c = v.vars.c;
                break;
            case 3:
            {
                //new (&this -> vars.str) char*();
                this -> vars.str = nullptr;
                if(v.vars.str == nullptr) return;
                std::size_t size = std::strlen(v.vars.str);
                this -> vars.str = (char*) malloc(size + 1);
                if(!this -> vars.str) return;
                for(std::size_t i = 0; i <= size; ++i) this -> vars.str[i] = v.vars.str[i];
                break;
            }
            default:
            {
                this -> type = v.type;
                this -> vars.arr = nullptr;
                std::size_t size = v.type - 4;
                if(size == 0) return;    
                this -> vars.arr = (var*) malloc(size * sizeof(var));     
                for(std::size_t i = 0; i < size; ++i) new (&this->vars.arr[i]) var(v.vars.arr[i]); 
                break;   
            }
            
        }
    }

    //Move constructor
    var(var&& v) noexcept
    {
        this -> type = v.type;
        switch(v.type)
        {
            case 0:            
                this -> vars.lli = v.vars.lli;
                break;            
            case 1:            
                this -> vars.lf = v.vars.lf;
                break;            
            case 2:            
                this -> vars.c = v.vars.c;
                break;            
            case 3:            
                this -> vars.str = v.vars.str;
                v.vars.str = nullptr;
                break;        
            default:
                this -> vars.arr = v.vars.arr;
                v.vars.arr = nullptr;
                break;
                
        }
    }

    //Move assignment operator
    var& operator=(var&& v) noexcept 
    {
        if(this == &v) return *this;
        this -> ~var();
        new(this) var(std::move(v));
        return *this;
    }

    //Destructor
    ~var()
    {
        switch(this -> type)
        {
            case 0: case 1: case 2: break;
            case 3: free(this -> vars.str); this -> vars.str = nullptr; break;
            default: 
            {
                if(this -> vars.arr == nullptr) return;
                for(std::size_t i = 0; i < (this -> type - 4); ++i) 
                this -> vars.arr[i].~var(); 
            
                free(this -> vars.arr);                 
                this -> vars.arr = nullptr; 
                break;
            }
        }
    }
    
    // Operator= overload
    var& operator= (long long int lli)
    {
        if(this -> type == 3) free(this -> vars.str);
        this -> type = 0;
        this -> vars.lli = lli;
        return *this;
    }
    var& operator= (int i)
    {
        return *this = static_cast<long long int>(i);
    }
    var& operator= (double lf)
    {
        if(this -> type == 3) free(this -> vars.str);
        this -> type = 1;
        this -> vars.lf = lf;
        return *this;
    }
    var& operator= (float f)
    {
        return *this = static_cast<double>(f);
    }
    var& operator= (char c)
    {
        if(this -> type == 3) free(this -> vars.str);
        this -> type = 2;
        this -> vars.c = c;
        return *this;
    }
    var& operator= (const char* str)
    {
        if(str == nullptr) 
        {
            if(this -> type == 3)
            {
                if(this -> vars.str != nullptr)
                { 
                    free(this -> vars.str);
                    this -> vars.str = nullptr;
                }
            }
            else
            {
                this -> type = 3;
                this -> vars.str = nullptr;
                //new (&this -> vars.str) char*();
            }
            return *this;
        }
        std::size_t size = std::strlen(str);
        char* buf = (char*)malloc(size + 1);
        if(!buf) return *this;
        std::memcpy(buf, str, size + 1);

        if(this -> type != 3) 
        {
            this -> type = 3;
            this -> vars.str = nullptr;
            //new (&this -> vars.str) char*();
        }
        else if(this -> vars.str != nullptr) free(this -> vars.str);

        this -> vars.str = buf;
        return *this;
    }

    var& operator=(std::initializer_list<var> list)
    {
        var temp(list);
        if(this -> type > 2) this -> ~var();
        new (this) var(std::move(temp));
        return *this;
    }

    // Copy assignment operator
    var& operator= (const var& v)
    {
        if(this == &v) return *this;
        this -> ~var();
        new (this) var(v);
        return *this;
    }
    
    // operator++ overload, both prefix and postfix
    var& operator++ ()
    {
        switch (type)
        {
            case 0:
                ++vars.lli;
                break;
            case 1:
                ++vars.lf;
                break;
            case 2:
                ++vars.c;
                break;  
            case 3: 
                throw std::invalid_argument("Invalid use of string in operator++"); 
                break;
            default:
                throw std::invalid_argument("Invalid var type for operator++");    
                break;          
        }

        return *this;        
    }
    var operator++ (int)
    {
        var old = *this;
        ++(*this);
        return old;   
    }

    // operator-- overload, both prefix and postfix
    var& operator-- ()
    {
        switch (type)
        {
            case 0:
                --vars.lli;
                break;
            case 1:
                --vars.lf;
                break;
            case 2:
                --vars.c;
                break;  
                case 3: 
            throw std::invalid_argument("Invalid use of string in operator--"); 
            break;
            default:
                throw std::invalid_argument("Invalid var type for operator--");    
                break;          
        }

        return *this;        
    }
    var operator-- (int)
    {
        var old = *this;
        --(*this);
        return old;   
    }

    std::size_t Size() const
    {
        switch(this -> type)
        {
            case 0:
                throw std::invalid_argument("Can't use size() with integer"); break;
            case 1:
                throw std::invalid_argument("Can't use size() with double"); break;
            case 2:
                return 1; break;
            case 3:
                if(this -> vars.str == nullptr) return 0;
                return std::strlen(this -> vars.str);
            default:            
                return this -> type - 4; break;            
        }            
    }

    var& Append(const var& v)
    {
        return *this = *this + v;        
    }

    var& operator[] (std::size_t num)
    {
        switch(this -> type)
        {
            case 0: throw std::invalid_argument("Subscript operator can't be used on var holding an int"); break;
            case 1: throw std::invalid_argument("Subscript operator can't be used on var holding a double"); break;
            case 2: throw std::invalid_argument("Subscript operator can't be used on var holding a char"); break;
            case 3: throw std::invalid_argument("Subscript operator can't be used on var holding a string"); break;
            default:
            {
                if(this -> vars.arr == nullptr) throw std::invalid_argument("Subscript operator can't be used on var holding a null array");
                if(num < 0 || num >= this -> type - 4) throw std::out_of_range("Index out of range");
                var& a = this -> vars.arr[num];
                return a;
                break;
            }
        }
    }

    const var& operator[] (std::size_t num) const
    {
        switch(this -> type)
        {
            case 0: throw std::invalid_argument("Subscript operator can't be used on var holding an int"); break;
            case 1: throw std::invalid_argument("Subscript operator can't be used on var holding a double"); break;
            case 2: throw std::invalid_argument("Subscript operator can't be used on var holding a char"); break;
            case 3: throw std::invalid_argument("Subscript operator can't be used on var holding a string"); break;
            default:
            {
                if(this -> vars.arr == nullptr) throw std::invalid_argument("Subscript operator can't be used on var holding a null array");
                if(num < 0 || num >= this -> type - 4) throw std::out_of_range("Index out of range");
                var& a = this -> vars.arr[num];
                return a;
                break;
            }
        }
    }
};

// Operator+ overload
var operator+ (const var& l, const var& r)
{
    switch(l.type)
    {
        case 0:
            switch(r.type)
            {
                case 0: return var(l.vars.lli + r.vars.lli); break;
                case 1: return var(static_cast<double>(l.vars.lli) + r.vars.lf); break;
                case 2: return var(l.vars.lli + static_cast<long long int>(r.vars.c)); break;
                case 3: throw std::invalid_argument("Invalid use of string for rvalue in operator+"); break;
                default: throw std::invalid_argument("Invalid var type for rvalue in operator+"); break;
            }
            break;
        case 1:
            switch (r.type)
            {
                case 0: return var(l.vars.lf + static_cast<double>(r.vars.lli)); break;
                case 1: return var(l.vars.lf + r.vars.lf); break;
                case 2: return var(l.vars.lf + static_cast<double>(r.vars.c)); break;
                case 3: throw std::invalid_argument("Invalid use of string for rvalue in operator+"); break;
                default: throw std::invalid_argument("Invalid var type for rvalue in operator+"); break;
            }
            break;
        case 2:
            switch (r.type)
            {
                case 0: return var(static_cast<long long int>(l.vars.c) + r.vars.lli); break;
                case 1: return var(static_cast<double>(l.vars.c) + r.vars.lf); break;
                case 2: return var(l.vars.c + r.vars.c); break;
                case 3: 
                {
                    var a;
                    if(r.vars.str == nullptr)
                    {
                        a = l;
                        return a;
                    }
                    a.type = 3;
                    std::size_t size = std::strlen(r.vars.str);
                    char* buf = (char*)malloc(size + 2);
                    if(!buf)
                    {
                        a.vars.str = nullptr;
                        return a;
                    } 
                    buf[0] = l.vars.c;
                    for(std::size_t i = 1; i <= size + 1; ++i)
                    buf[i] = r.vars.str[i-1];
                    a.vars.str = buf;
                    return a;                    
                }
                break;
                default: throw std::invalid_argument("Invalid var type for rvalue in operator+"); break;
            }
            break;
        case 3:
            switch(r.type)
            {
                case 2:
                {
                    var a;
                    a.type = 3;
                    if(l.vars.str == nullptr) 
                    {
                        a.vars.str = nullptr;
                        return a;
                        break;
                    }
                    std::size_t size = std::strlen(l.vars.str);
                    char* buf = (char*)malloc(size + 2);
                    if(!buf)
                    {
                        a.vars.str = nullptr;
                        return a;
                        break;
                    }
                    std::memcpy(buf, l.vars.str, size);
                    buf[size] = r.vars.c;
                    buf[size+1] = '\0';
                    a.vars.str = buf;
                    return a;
                    break;
                }
                break; 
                case 3:
                {
                    var a;
                    a.type = 3;
                    a.vars.str = nullptr;
                    int lsize = 0, rsize = 0;
                    if(l.vars.str != nullptr) lsize = std::strlen(l.vars.str);
                    if(r.vars.str != nullptr) rsize = std::strlen(r.vars.str);
                    if(lsize + rsize == 0) return a;
                    char* buf = (char*)malloc(lsize + rsize + 1);
                    if(!buf)
                    {
                        a.vars.str = nullptr;
                        return a;
                        break;
                    }
                    if(lsize > 0) std::memcpy(buf, l.vars.str, lsize);
                    if(rsize > 0) std::memcpy(buf + lsize, r.vars.str, rsize);
                    buf[lsize + rsize] = '\0';
                    a.vars.str = buf;
                    return a;
                    
                }
                break;
                default: throw std::invalid_argument("Invalid use of string for lvalue in operator+"); break;
            }
        default:
            var a;
            switch(r.type)
            {
                case 0: case 1: case 2: case 3:
                {
                    std::size_t size = l.type - 4;
                    a.vars.arr = (var*)malloc((size+1) * sizeof(var));
                    if(!a.vars.arr)
                    {
                        a.vars.arr = nullptr;
                        a.type = 4;
                        return a;
                    }
                    for(std::size_t i = 0; i < size; ++i)
                    new (&a.vars.arr[i]) var(l.vars.arr[i]);
                    new (&a.vars.arr[size]) var(r);
                    a.type = l.type + 1;
                    return a;
                }
                default:
                {
                    std::size_t lsize = l.type - 4, rsize = r.type - 4;
                    a.vars.arr = (var*)malloc((lsize+rsize) * sizeof(var));
                    if(!a.vars.arr)
                    {
                        a.vars.arr = nullptr;
                        a.type = 4;
                        return a;
                    }
                    for(std::size_t i = 0; i < lsize; ++i)
                    new (&a.vars.arr[i]) var(l.vars.arr[i]);
                    for(std::size_t i = 0; i < rsize; ++i)
                    new (&a.vars.arr[lsize + i]) var(r.vars.arr[i]);
                    a.type = lsize + rsize + 4;
                    return a;
                }

            }
            break;
    }
}


// Operator- overload
var operator- (const var& l, const var& r)
{
    switch(l.type)
    {
        case 0:
            switch(r.type)
            {
                case 0: return var(l.vars.lli - r.vars.lli); break;
                case 1: return var(static_cast<double>(l.vars.lli) - r.vars.lf); break;
                case 2: return var(l.vars.lli - static_cast<long long int>(r.vars.c)); break;
                case 3: throw std::invalid_argument("Invalid use of string for rvalue in operator-"); break;
                default: throw std::invalid_argument("Invalid var type for rvalue in operator-"); break;
            }
            break;
        case 1:
            switch (r.type)
            {
                case 0: return var(l.vars.lf - static_cast<double>(r.vars.lli)); break;
                case 1: return var(l.vars.lf - r.vars.lf); break;
                case 2: return var(l.vars.lf - static_cast<double>(r.vars.c)); break;
                case 3: throw std::invalid_argument("Invalid use of string for rvalue in operator-"); break;
                default: throw std::invalid_argument("Invalid var type for rvalue in operator-"); break;
            }
            break;
        case 2:
            switch (r.type)
            {
                case 0: return var(static_cast<long long int>(l.vars.c) - r.vars.lli); break;
                case 1: return var(static_cast<double>(l.vars.c) - r.vars.lf); break;
                case 2: return var(l.vars.c - r.vars.c); break;
                case 3: throw std::invalid_argument("Invalid use of string for rvalue in operator-"); break;
                default: throw std::invalid_argument("Invalid var type for rvalue in operator-"); break;
            }
            break;
        case 3:
            throw std::invalid_argument("Invalid use of string for lvalue in operator-"); break;
        default:
            throw std::invalid_argument("Invalid var type for lvalue in operator-");
            break;
    }
}

// Operator* overload
var operator* (const var& l, const var& r)
{
    switch(l.type)
    {
        case 0:
            switch(r.type)
            {
                case 0: return var(l.vars.lli * r.vars.lli); break;
                case 1: return var(static_cast<double>(l.vars.lli) * r.vars.lf); break;
                case 2: return var(l.vars.lli * static_cast<long long int>(r.vars.c)); break;
                case 3:
                { 
                    var a;
                    a.type = 3;
                    a.vars.str = nullptr;
                    if(l.vars.lli < 0) throw std::invalid_argument("String can't be multiplied by a negative number");
                    if(r.vars.str == nullptr || l.vars.lli == 0) { return a; }
                    std::size_t size = std::strlen(r.vars.str);
                    if(size == 0)
                    { 
                        a.vars.str = (char*)malloc(1);
                        if(a.vars.str) a.vars.str[0] = '\0'; 
                        return a; 
                    }
                    if(static_cast<std::size_t>(l.vars.lli) > (SIZE_MAX - 1) / size)
                    throw std::invalid_argument("Resulting string from operator* is too long");
                    char* buf = (char*)malloc(size * l.vars.lli + 1);
                    if(!buf)
                    {
                        a.vars.str = nullptr;
                        return a;
                    }
                    for(long long int i = 0; i < l.vars.lli; ++i) 
                        std::memcpy(buf + size * i, r.vars.str, size);
                    buf[size * l.vars.lli] = '\0';
                    a.vars.str = buf;
                    return a;               
                }
                break;
                default: throw std::invalid_argument("Invalid var type for rvalue in operator*"); break;
            }
            break;
        case 1:
            switch (r.type)
            {
                case 0: return var(l.vars.lf * static_cast<double>(r.vars.lli)); break;
                case 1: return var(l.vars.lf * r.vars.lf); break;
                case 2: return var(l.vars.lf * static_cast<double>(r.vars.c)); break;
                case 3: throw std::invalid_argument("Invalid use of string for rvalue in operator*"); break;
                default: throw std::invalid_argument("Invalid var type for rvalue in operator*"); break;
            }
            break;
        case 2:
            switch (r.type)
            {
                case 0: return var(static_cast<long long int>(l.vars.c) * r.vars.lli); break;
                case 1: return var(static_cast<double>(l.vars.c) * r.vars.lf); break;
                case 2: return var(l.vars.c * r.vars.c); break;
                case 3: throw std::invalid_argument("Invalid use of string for rvalue in operator*"); break;
                default: throw std::invalid_argument("Invalid var type for rvalue in operator*"); break;
            }
            break;
        case 3: 
            switch(r.type)
            {
                case 0:
                { 
                    var a;
                    a.type = 3;
                    if(r.vars.lli < 0) throw std::invalid_argument("String can't be multiplied by a negative number");
                    if(l.vars.str == nullptr || r.vars.lli == 0) { a.vars.str = nullptr; return a; }
                    std::size_t size = std::strlen(l.vars.str);
                    if(size == 0)
                    { 
                        a.vars.str = (char*)malloc(1);
                        if(a.vars.str) a.vars.str[0] = '\0'; 
                        return a; 
                    }
                    if(static_cast<std::size_t>(r.vars.lli) > (SIZE_MAX - 1) / size)
                    throw std::invalid_argument("Resulting string from operator* is too long");
                    char* buf = (char*)malloc(size * r.vars.lli + 1);
                    if(!buf)
                    {
                        a.vars.str = nullptr;
                        return a;
                    }
                    for(long long int i = 0; i < r.vars.lli; ++i) 
                        std::memcpy(buf + size * i, l.vars.str, size);
                    buf[size * r.vars.lli] = '\0';
                    a.vars.str = buf;
                    return a;               
                }
                default: throw std::invalid_argument("Invalid use of string for lvalue in operator*"); break;

            }

            
        default:
            throw std::invalid_argument("Invalid var type for lvalue in operator*");
            break;
    }
}
// Operator/ overload
var operator/ (const var& l, const var& r)
{
    double a, b;
    switch(l.type)
    {
        case 0: a = static_cast<double>(l.vars.lli); break;
        case 1: a = l.vars.lf; break;
        case 2: a = static_cast<double>(l.vars.c); break;
        case 3: throw std::invalid_argument("Invalid use of string for lvalue in operator/"); break;
        default: throw std::invalid_argument("Invalid var type for lvalue in operator/"); break;
    }
    switch(r.type)
    {
        case 0: b = static_cast<double>(r.vars.lli); break;
        case 1: b = r.vars.lf; break;
        case 2: b = static_cast<double>(r.vars.c); break;
        case 3: throw std::invalid_argument("Invalid use of string for rvalue in operator/"); break;
        default: throw std::invalid_argument("Invalid var type for rvalue in operator/"); break;
    }
    if(b == 0) throw std::invalid_argument("Division by zero"); 
    return var(a/b);
}

// Operator% overload
var operator% (const var& l, const var& r)
{
    switch(l.type)
    {
        case 0:
            switch(r.type)
            {
                case 0: return var(l.vars.lli % r.vars.lli); break;
                case 1: return var(fmod(static_cast<double>(l.vars.lli), r.vars.lf)); break;
                case 2: return var(l.vars.lli % static_cast<long long int>(r.vars.c)); break;
                case 3: throw std::invalid_argument("Invalid use of string for rvalue in operator%"); break;
                default: throw std::invalid_argument("Invalid var type for rvalue in operator%"); break;
            }
            break;
        case 1:
            switch (r.type)
            {
                case 0: return var(fmod(l.vars.lf, static_cast<double>(r.vars.lli))); break;
                case 1: return var(fmod(l.vars.lf , r.vars.lf)); break;
                case 2: return var(fmod(l.vars.lf , static_cast<double>(r.vars.c))); break;
                case 3: throw std::invalid_argument("Invalid use of string for rvalue in operator%"); break;
                default: throw std::invalid_argument("Invalid var type for rvalue in operator%"); break;
            }
            break;
        case 2:
            switch (r.type)
            {
                case 0: return var(static_cast<long long int>(l.vars.c) % r.vars.lli); break;
                case 1: return var(fmod(static_cast<double>(l.vars.c) , r.vars.lf)); break;
                case 2: return var(l.vars.c % r.vars.c); break;
                case 3: throw std::invalid_argument("Invalid use of string for rvalue in operator%"); break;
                default: throw std::invalid_argument("Invalid var type for rvalue in operator%"); break;
            }
            break;
        case 3: 
            throw std::invalid_argument("Invalid use of string for lvalue in operator%"); break;
        default:
            throw std::invalid_argument("Invalid var type for lvalue in operator%");
            break;
    }
}

// Overloads of operators +=, -=, *=, /= and %=
var& operator+= (var& l, const var& r)
{
    return (l = l + r);
}
var& operator-= (var& l, const var& r)
{
    return (l = l - r);
}
var& operator*= (var& l, const var& r)
{
    return (l = l * r);
}
var& operator/= (var& l, const var& r)
{
    return (l = l / r);
}
var& operator%= (var& l, const var& r)
{
    return (l = l % r);
}

bool operator> (const var& l, const var& r)
{
    switch(l.type)
    {
        case 0:        
            switch(r.type)
            {
                case 0: return l.vars.lli > r.vars.lli; break;
                case 1: return static_cast<double>(l.vars.lli) > r.vars.lf; break;
                case 2: return l.vars.lli > static_cast<long long int>(r.vars.c); break;
                case 3: throw std::invalid_argument("Operator> can't be used between int and string"); break;
                default: throw std::invalid_argument("Operator> can't be used between with array"); break;
            }
            break;       
        case 1:        
            switch(r.type)
            {
                case 0: return l.vars.lf > static_cast<double>(r.vars.lli); break;
                case 1: return l.vars.lf > r.vars.lf; break;
                case 2: return l.vars.lf > static_cast<double>(r.vars.c); break;
                case 3: throw std::invalid_argument("Operator> can't be used between float and string"); break;
                default: throw std::invalid_argument("Operator> can't be used with array"); break;
            }
            break;
        
        case 2:
            switch(r.type)
            {
                case 0: return static_cast<long long int>(l.vars.c) > r.vars.lli; break;
                case 1: return static_cast<double>(l.vars.c) > r.vars.lf; break;
                case 2: return l.vars.c > r.vars.c; break;
                case 3:
                {
                    char c[2] = {l.vars.c, '\0'};
                    return std::strcmp(c, (r.vars.str==nullptr)?"":r.vars.str) > 0;
                    break;
                }
                default: throw std::invalid_argument("Operator> can't be used with array"); break;
            }
            break;
        case 3: 
            switch(r.type)
            {
                case 0: throw std::invalid_argument("Operator> can't be used between string and int"); break;
                case 1: throw std::invalid_argument("Operator> can't be used between string and double"); break;
                case 2:
                {
                    char c[2] = {r.vars.c, '\0'};
                    return std::strcmp((l.vars.str==nullptr)?"":l.vars.str, c) > 0;
                    break;
                }
                case 3:
                    return std::strcmp((l.vars.str==nullptr)?"":l.vars.str, (r.vars.str==nullptr)?"":r.vars.str ) > 0;
                    break;
                default: throw std::invalid_argument("Operator> can't be used with array"); break;
            }
        default: throw std::invalid_argument("Operator> can't be used with array"); break;        
    }
}

bool operator< (const var& l, const var& r)
{
    return r > l;
}

bool operator== (const var& l, const var& r)
{
    switch(l.type)
    {
        case 0:        
            switch(r.type)
            {
                case 0: return l.vars.lli == r.vars.lli; break;
                case 1: return static_cast<double>(l.vars.lli) == r.vars.lf; break;
                case 2: return l.vars.lli == static_cast<long long int>(r.vars.c); break;
                case 3: throw std::invalid_argument("Operator== can't be used between int and string"); break;
                default: throw std::invalid_argument("Operator== can't be used between with array"); break;
            }
            break;       
        case 1:        
            switch(r.type)
            {
                case 0: return l.vars.lf == static_cast<double>(r.vars.lli); break;
                case 1: return l.vars.lf == r.vars.lf; break;
                case 2: return l.vars.lf == static_cast<double>(r.vars.c); break;
                case 3: throw std::invalid_argument("Operator== can't be used between float and string"); break;
                default: throw std::invalid_argument("Operator== can't be used with array"); break;
            }
            break;
        
        case 2:
            switch(r.type)
            {
                case 0: return static_cast<long long int>(l.vars.c) == r.vars.lli; break;
                case 1: return static_cast<double>(l.vars.c) == r.vars.lf; break;
                case 2: return l.vars.c == r.vars.c; break;
                case 3:
                {
                    char c[2] = {l.vars.c, '\0'};
                    return std::strcmp(c, (r.vars.str==nullptr)?"":r.vars.str) == 0;
                    break;
                }
                default: throw std::invalid_argument("Operator== can't be used with array"); break;
            }
            break;
        case 3: 
            switch(r.type)
            {
                case 0: throw std::invalid_argument("Operator== can't be used between string and int"); break;
                case 1: throw std::invalid_argument("Operator== can't be used between string and double"); break;
                case 2:
                {
                    char c[2] = {r.vars.c, '\0'};
                    return std::strcmp((l.vars.str==nullptr)?"":l.vars.str, c) == 0;
                    break;
                }
                case 3:
                    return std::strcmp((l.vars.str==nullptr)?"":l.vars.str, (r.vars.str==nullptr)?"":r.vars.str ) == 0;
                    break;
                default: throw std::invalid_argument("Operator== can't be used with array"); break;
            }
        default: throw std::invalid_argument("Operator== can't be used with array"); break;        
    }
}

bool operator!= (const var& l, const var& r)
{
    return !(l == r);
}

bool operator>= (const var& l, const var& r)
{
    return (l > r) || (l == r);
}

bool operator<= (const var& l, const var& r)
{
    return (l < r) || (l == r);
}

std::ostream& operator<<(std::ostream& stream, const var& v)
{
    switch(v.type)
    {
        case 0: stream<<v.vars.lli; break;
        case 1: stream<<v.vars.lf; break;
        case 2: if(v.vars.c == '\0') stream<<"\\0"; else stream<<v.vars.c; break;
        case 3: 
            if(v.vars.str != nullptr) stream<<v.vars.str;
            else stream<<"\"\"";
            break;
        default:
            if(v.vars.arr == nullptr) { stream<<"{}"; return stream; }         
            stream<<'{';
            for(std::size_t i = 0; i < v.type - 4; ++i)
            {
                switch(v.vars.arr[i].type)
                {                   
                    case 2: stream<<'\''<<v.vars.arr[i]<<'\''; break;
                    case 3: stream<<'\"'<<v.vars.arr[i]<<'\"'; break;
                    default: stream << v.vars.arr[i]; break;
                }                                                               
                if(v.type - 4 - i != 1) stream<<", ";
            }
            stream<<'}';            
    }
    return stream;
}
std::istream& operator>>(std::istream& stream, var& v)
{
    if(v.type == 3)
    {
        free(v.vars.str);
        v.vars.str = nullptr;
    }    
    std::string str;
    stream>>str;
    int type = -1;
    int str_size = str.size();
    int isNegative = 0;
    if(str_size == 1)
    {
        if(std::isdigit(static_cast<unsigned char>(str[0])))
        {
            v.type = 0;
            v.vars.lli = str[0] - '0';
        }
        else
        {
            v.type = 2;
            v.vars.c = str[0];
        }
    }
    else if(str_size == 3 && str[0] == '\'' && str[2] == '\'')
    {
        v.type = 2;
        v.vars.c = str[1];        
    }
    else 
    {
        for(int i = 0; i < str_size; ++i)
        {          
            if(std::isdigit(str[i])) { if(type == -1) type = 0; }
            else if(i == 0 && str[i] == '-') isNegative = 1;
            else if(str[i] == '.' && type == 0) type = 1;
            else
            {
                type = 3;
                break;
            }
        }
        v.type = type;

        switch(type)
        {
            case 0:
            {
                long long int a = 0;
                for(int i = 0; i < str_size; ++i)
                {
                    if(str[i] == '-') ++i;
                    a *= 10;
                    a += str[i] - '0';
                }
                if(isNegative) a *= -1;
                v.vars.lli = a;
                break;
            }
            case 1:
            {
                int decimalCount = 0;
                int decimalFound = 0;
                double d = 0;
                for(int i = 0; i < str_size; ++i)
                {                    
                    if(str[i] == '-') { isNegative = 1; continue; }
                    else if(str[i] == '.') { decimalFound = 1; continue; }
                    else if(decimalFound) ++decimalCount;
                    d *= 10;
                    d += str[i] - '0';
                }
                if(isNegative) d *= -1;
                while(decimalCount--) d /= 10;
                v.vars.lf = d;
                break;
            }  
            case 3:
            {
                v.vars.str = (char*) malloc(str_size + 1);
                for(int i = 0; i <= str_size; ++i) v.vars.str[i] = str[i];
                break;
            }
        }
    }
    return stream;
}