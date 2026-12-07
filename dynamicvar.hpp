#include <iostream>
#include <stdexcept>
#include <math.h>
#include <string>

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
    };
    variables vars = {};
    
    // Constructors
    var()
    {
        this -> type = 0;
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
    
    // Operator= overload
    var& operator= (long long int lli)
    {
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
        this -> type = 2;
        this -> vars.c = c;
        return *this;
    }
    var& operator= (const var& v)
    {
        switch(v.type)
        {
            case 0: type = 0; this -> vars.lli = v.vars.lli; break;                                                
            case 1: type = 1; this -> vars.lf = v.vars.lf; break;
            case 2: type = 2; this -> vars.c = v.vars.c; break;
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
            default:
                throw std::invalid_argument("Invalid var type for operator++");    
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
                default: throw std::invalid_argument("Invalid var type for rvalue in operator+"); break;
            }
            break;
        case 1:
            switch (r.type)
            {
                case 0: return var(l.vars.lf + static_cast<double>(r.vars.lli)); break;
                case 1: return var(l.vars.lf + r.vars.lf); break;
                case 2: return var(l.vars.lf + static_cast<double>(r.vars.c)); break;
                default: throw std::invalid_argument("Invalid var type for rvalue in operator+"); break;
            }
            break;
        case 2:
            switch (r.type)
            {
                case 0: return var(static_cast<long long int>(l.vars.c) + r.vars.lli); break;
                case 1: return var(static_cast<double>(l.vars.c) + r.vars.lf); break;
                case 2: return var(l.vars.c + r.vars.c); break;
                default: throw std::invalid_argument("Invalid var type for rvalue in operator+"); break;
            }
            break;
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
                default: throw std::invalid_argument("Invalid var type for rvalue in operator+"); break;
            }
            break;
        case 1:
            switch (r.type)
            {
                case 0: return var(l.vars.lf - static_cast<double>(r.vars.lli)); break;
                case 1: return var(l.vars.lf - r.vars.lf); break;
                case 2: return var(l.vars.lf - static_cast<double>(r.vars.c)); break;
                default: throw std::invalid_argument("Invalid var type for rvalue in operator+"); break;
            }
            break;
        case 2:
            switch (r.type)
            {
                case 0: return var(static_cast<long long int>(l.vars.c) - r.vars.lli); break;
                case 1: return var(static_cast<double>(l.vars.c) - r.vars.lf); break;
                case 2: return var(l.vars.c - r.vars.c); break;
                default: throw std::invalid_argument("Invalid var type for rvalue in operator+"); break;
            }
            break;
        default:
            throw std::invalid_argument("Invalid var type for lvalue in operator+");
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
                default: throw std::invalid_argument("Invalid var type for rvalue in operator+"); break;
            }
            break;
        case 1:
            switch (r.type)
            {
                case 0: return var(l.vars.lf * static_cast<double>(r.vars.lli)); break;
                case 1: return var(l.vars.lf * r.vars.lf); break;
                case 2: return var(l.vars.lf * static_cast<double>(r.vars.c)); break;
                default: throw std::invalid_argument("Invalid var type for rvalue in operator+"); break;
            }
            break;
        case 2:
            switch (r.type)
            {
                case 0: return var(static_cast<long long int>(l.vars.c) * r.vars.lli); break;
                case 1: return var(static_cast<double>(l.vars.c) * r.vars.lf); break;
                case 2: return var(l.vars.c * r.vars.c); break;
                default: throw std::invalid_argument("Invalid var type for rvalue in operator+"); break;
            }
            break;
        default:
            throw std::invalid_argument("Invalid var type for lvalue in operator+");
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
        default: throw std::invalid_argument("Invalid var type for lvalue in operator/"); break;
    }
    switch(r.type)
    {
        case 0: b = static_cast<double>(r.vars.lli); break;
        case 1: b = r.vars.lf; break;
        case 2: b = static_cast<double>(r.vars.c); break;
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
                default: throw std::invalid_argument("Invalid var type for rvalue in operator+"); break;
            }
            break;
        case 1:
            switch (r.type)
            {
                case 0: return var(fmod(l.vars.lf, static_cast<double>(r.vars.lli))); break;
                case 1: return var(fmod(l.vars.lf , r.vars.lf)); break;
                case 2: return var(fmod(l.vars.lf , static_cast<double>(r.vars.c))); break;
                default: throw std::invalid_argument("Invalid var type for rvalue in operator+"); break;
            }
            break;
        case 2:
            switch (r.type)
            {
                case 0: return var(static_cast<long long int>(l.vars.c) % r.vars.lli); break;
                case 1: return var(fmod(static_cast<double>(l.vars.c) , r.vars.lf)); break;
                case 2: return var(l.vars.c % r.vars.c); break;
                default: throw std::invalid_argument("Invalid var type for rvalue in operator+"); break;
            }
            break;
        default:
            throw std::invalid_argument("Invalid var type for lvalue in operator+");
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
        default: throw std::invalid_argument("Invalid var type in operator<<");
    }
    return stream;
}
/*std::istream& operator>>(std::istream& stream, var& v)
{
    std::string str;
    int t = 0;
    stream>>str;
    for(int i = 0; i < str.size(); ++i)
    {
        switch(str[i])
        {
            case '0':
            case '1':
            case '2':
            case '3':
            case '4':
            case '5':
            case '6':
            case '7':
            case '8':
            case '9':
                break;
            case '.':
                t = 1;
                break;
                
        }
    }
    switch(v.type)
    {
        case 0: stream>>v.vars.lli; break;
        case 1: stream>>v.vars.lf; break;
        case 2: stream>>v.vars.c; break;
        default: throw std::invalid_argument("Invalid var type in operator>>");
    }
    return stream;
}*/