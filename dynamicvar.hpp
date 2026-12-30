#include <iostream>
#include <stdexcept>
#include <math.h>
#include <string>
#include <cctype>
#include <cstring>

class var
{
    
    public:

    // Friends
    friend var operator+ (const var&, const var&);
    friend var operator- (const var&, const var&);
    friend var operator* (const var&, const var&);
    friend var operator/ (const var&, const var&);
    friend var operator% (const var&, const var&);
    
    //Variables

    int type; // 0 -> long long int, 1 -> double, 2 -> char

    union variables
    {
        long long int lli;
        double lf;
        char c;
        char* str;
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

    var(const var& v)
    {
        switch(v.type)
        {
            case 0:
                this -> type = 0;
                this -> vars.lli = v.vars.lli;
                break;
            case 1:
                this -> type = 1;
                this -> vars.lf = v.vars.lf;
                break;
            case 2:
                this -> type = 2;
                this -> vars.c = v.vars.c;
                break;
            case 3:
            {
                this -> type = 3;
                //new (&this -> vars.str) char*();
                if(v.vars.str == nullptr) 
                {
                    this -> vars.str = nullptr;
                    return;
                }
                std::size_t size = std::strlen(v.vars.str);
                this -> vars.str = (char*) malloc(size + 1);
                if(!this -> vars.str) return;
                for(std::size_t i = 0; i <= size; ++i) this -> vars.str[i] = v.vars.str[i];
                break;
            }
            default:
            {
                this -> type = 0;
                this -> vars.lli = 0; 
                break;
            }
        }
    }

    //Move constructor
    var(var&& v) noexcept
    {
        switch(v.type)
        {
            case 0:            
                this -> type = 0;
                this -> vars.lli = v.vars.lli;
                break;            
            case 1:            
                this -> type = 1;
                this -> vars.lf = v.vars.lf;
                break;            
            case 2:            
                this -> type = 2;
                this -> vars.c = v.vars.c;
                break;            
            case 3:            
                this -> type = 3;
                this -> vars.str = v.vars.str;
                v.vars.str = nullptr;
                break;        
            default:
                this -> type = 0;
                this -> vars.lli = 0; 
                break;
        }
    }

    //Move assignment operator
    var& operator=(var&& v) noexcept 
    {
        if(this == &v) return *this;
        if(this -> type == 3) 
        {
            free(this -> vars.str);
            this -> vars.str = nullptr;
        }
        switch(v.type)
        {
            case 0:
                this -> type = 0;
                this -> vars.lli = v.vars.lli;
                break;
            case 1:
                this -> type = 1;
                this -> vars.lf = v.vars.lf;
                break;
            case 2:
                this -> type = 2;
                this -> vars.c = v.vars.c;
                break;
            case 3:
                this -> type = 3;
                this -> vars.str = v.vars.str;
                v.vars.str = nullptr;
                break;
            default:
                this -> type = 0;
                this -> vars.lli = 0;
                break;

        }
        return *this;
    }

    //Destructor
    ~var()
    {
        if((this -> type) == 3) { free(this -> vars.str); this -> vars.str = nullptr; }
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
    var& operator= (const var& v)
    {
        if(this == &v) return *this;
        if(this -> type == 3 && this -> vars.str != nullptr)
        {
            free(this -> vars.str);
            this -> vars.str = nullptr;
        }
        switch(v.type)
        {
            case 0: this -> type = 0; this -> vars.lli = v.vars.lli; break;                                                
            case 1: this -> type = 1; this -> vars.lf = v.vars.lf; break;
            case 2: this -> type = 2; this -> vars.c = v.vars.c; break;
            case 3:
            {
                this -> type = 3;
                if(v.vars.str == nullptr) return *this;
                std::size_t size = std::strlen(v.vars.str);
                char* buf = (char*) malloc(size + 1);
                if(!buf) return *this;
                std::memcpy(buf, v.vars.str, size+1);
                this -> vars.str = buf;           
                 
            }  
            break; 
            default: throw std::invalid_argument("Invalid var type for rvalue in operator="); break;
        }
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

    std::size_t size()
    {
        if(this -> type == 3)
        {
            if(this -> vars.str == nullptr) return 0;
            return std::strlen(this -> vars.str);
        }
        else 
        switch(this -> type)
        {
            case 0:
                throw std::invalid_argument("Can't use size() with integer");
                break;
            case 1:
                throw std::invalid_argument("Can't use size() with double");
                break;
            case 2:
                return 1;
                break;
            default:
            {
                throw std::invalid_argument("Can't use size() with type " + 'f');//static_cast<char>(this -> type) + '0');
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
            throw std::invalid_argument("Invalid var type for lvalue in operator+");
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

std::ostream& operator<<(std::ostream& stream, const var& v)
{
    switch(v.type)
    {
        case 0: stream<<v.vars.lli; break;
        case 1: stream<<v.vars.lf; break;
        case 2: stream<<v.vars.c; break;
        case 3: 
            if(v.vars.str != nullptr) 
            { 
                for(std::size_t i = 0; i < std::strlen(v.vars.str); ++i) 
                    stream<<v.vars.str[i]; 
            } 
            break;
        default: throw std::invalid_argument("Invalid var type in operator<<");
    }
    return stream;
}
std::istream& operator>>(std::istream& stream, var& v)
{
    std::string str;
    stream>>str;
    int type = -1;
    int str_size = str.size();
    int isNegative = 0;
    if(str_size == 1)
    {
        if(std::isdigit(str[0]))
        {
            v.type = 0;
            v.vars.lli = str[0] - '0';
        }
        else
        {
            v.type = 2;
            v.vars.lli = str[0];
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
            //std::cout<<str_size;
            
            if(std::isdigit(str[i])) { if(type == -1) type = 0; }
            else if(i == 1 && str[i] == '-') isNegative = 1;
            else if(str[i] == '.' && type == 0) type = 1;
            else
            {
                type = 3;
                break;
            }
            /*if((std::isdigit(str[i]) && type == -1) || (i == 0 && str[i] == '-')) type = 0;
            else if(type == 0 && str[i] == '.' && !(i == 1 && str[0] == '-')) type = 1;
            else if(!std::isdigit(str[i])){ type = 3; break; }*/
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
                v.vars.str = (char*) realloc(v.vars.str, str_size * sizeof(int));
                for(int i = 0; i < str_size; ++i) v.vars.str[i] = str[i];
                break;
            }
        }
        // std::cout<<type;
    }

    /*switch(v.type)
    {
        case 0: stream>>v.vars.lli; break;
        case 1: stream>>v.vars.lf; break;
        case 2: stream>>v.vars.c; break;
        default: throw std::invalid_argument("Invalid var type in operator>>");
    }*/
    return stream;
}