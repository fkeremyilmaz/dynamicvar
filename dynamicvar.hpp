#include <iostream>
#include <stdexcept>

class var
{
    //Variables
    public:
    friend var operator+ (const var&, const var&);
    friend var operator- (const var&, const var&);
    friend var operator* (const var&, const var&);
    int type;

    union variables
    {
        int i;
        float f;
        char c;
    };
    variables vars = {};
    
    //Constructors
    var()
    {
        this -> type = 0;
    }
    var(int i)
    {
        this -> type = 0;
        this -> vars.i = i;
    }
    var(float f)
    {
        this -> type = 1;
        this -> vars.f = f;
    }
    var(char c)
    {
        this -> type = 2;
        this -> vars.c = c;
    }
    
    // = operator overload
    var operator= (int i)
    {
        this -> type = 0;
        this -> vars.i = i;
        return *this;
    }
    var operator= (float f)
    {
        this -> type = 1;
        this -> vars.f = f;
        return *this;
    }
    var operator= (char c)
    {
        this -> type = 2;
        this -> vars.c = c;
        return *this;
    }
    var operator= (const var& v)
    {
        switch(v.type)
        {
            case 0: type = 0; this -> vars.i = v.vars.i; break;                                                
            case 1: type = 1; this -> vars.f = v.vars.f; break;
            case 2: type = 2; this -> vars.c = v.vars.c; break;
            default: throw std::invalid_argument("Invalid var type for rvalue in operator="); break;
        }
        return *this;
    }
    
    // ++ operator overload, both prefix and postfix
    var operator++ ()
    {
        switch (type)
        {
            case 0:
                ++vars.i;
                break;
            case 1:
                ++vars.f;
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
        switch (type)
        {
            case 0:
                ++vars.i;
                break;
            case 1:
                ++vars.f;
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
    


};

// + operator overload
var operator+ (const var& l, const var& r)
{
    switch(l.type)
    {
        case 0:
            switch(r.type)
            {
                case 0: return var(l.vars.i + r.vars.i); break;
                case 1: return var(static_cast<float>(l.vars.i) + r.vars.f); break;
                case 2: return var(l.vars.i + static_cast<int>(r.vars.c)); break;
                default: throw std::invalid_argument("Invalid var type for rvalue in operator+"); break;
            }
            break;
        case 1:
            switch (r.type)
            {
                case 0: return var(l.vars.f + static_cast<float>(r.vars.i)); break;
                case 1: return var(l.vars.f + r.vars.f); break;
                case 2: return var(l.vars.f + static_cast<float>(r.vars.c)); break;
                default: throw std::invalid_argument("Invalid var type for rvalue in operator+"); break;
            }
            break;
        case 2:
            switch (r.type)
            {
                case 0: return var(static_cast<int>(l.vars.c) + r.vars.i); break;
                case 1: return var(static_cast<float>(l.vars.c) + r.vars.f); break;
                case 2: return var(l.vars.c + r.vars.c); break;
                default: throw std::invalid_argument("Invalid var type for rvalue in operator+"); break;
            }
            break;
        default:
            throw std::invalid_argument("Invalid var type for lvalue in operator+");
            break;
    }
}

// - operator overload
var operator- (const var& l, const var& r)
{
    switch(l.type)
    {
        case 0:
            switch(r.type)
            {
                case 0: return var(l.vars.i - r.vars.i); break;
                case 1: return var(static_cast<float>(l.vars.i) - r.vars.f); break;
                case 2: return var(l.vars.i - static_cast<int>(r.vars.c)); break;
                default: throw std::invalid_argument("Invalid var type for rvalue in operator+"); break;
            }
            break;
        case 1:
            switch (r.type)
            {
                case 0: return var(l.vars.f - static_cast<float>(r.vars.i)); break;
                case 1: return var(l.vars.f - r.vars.f); break;
                case 2: return var(l.vars.f - static_cast<float>(r.vars.c)); break;
                default: throw std::invalid_argument("Invalid var type for rvalue in operator+"); break;
            }
            break;
        case 2:
            switch (r.type)
            {
                case 0: return var(static_cast<int>(l.vars.c) - r.vars.i); break;
                case 1: return var(static_cast<float>(l.vars.c) - r.vars.f); break;
                case 2: return var(l.vars.c - r.vars.c); break;
                default: throw std::invalid_argument("Invalid var type for rvalue in operator+"); break;
            }
            break;
        default:
            throw std::invalid_argument("Invalid var type for lvalue in operator+");
            break;
    }
}

// * operator overload
var operator* (const var& l, const var& r)
{
    switch(l.type)
    {
        case 0:
            switch(r.type)
            {
                case 0: return var(l.vars.i * r.vars.i); break;
                case 1: return var(static_cast<float>(l.vars.i) * r.vars.f); break;
                case 2: return var(l.vars.i * static_cast<int>(r.vars.c)); break;
                default: throw std::invalid_argument("Invalid var type for rvalue in operator+"); break;
            }
            break;
        case 1:
            switch (r.type)
            {
                case 0: return var(l.vars.f * static_cast<float>(r.vars.i)); break;
                case 1: return var(l.vars.f * r.vars.f); break;
                case 2: return var(l.vars.f * static_cast<float>(r.vars.c)); break;
                default: throw std::invalid_argument("Invalid var type for rvalue in operator+"); break;
            }
            break;
        case 2:
            switch (r.type)
            {
                case 0: return var(static_cast<int>(l.vars.c) * r.vars.i); break;
                case 1: return var(static_cast<float>(l.vars.c) * r.vars.f); break;
                case 2: return var(l.vars.c * r.vars.c); break;
                default: throw std::invalid_argument("Invalid var type for rvalue in operator+"); break;
            }
            break;
        default:
            throw std::invalid_argument("Invalid var type for lvalue in operator+");
            break;
    }
}
// operator/ overload
var operator/ (const var& l, const var& r)
{
    switch(l.type)
    {
        case 0:
            switch(r.type)
            {
                case 0: if(r.vars.i == 0) throw std::invalid_argument("Division by zero"); else return var(static_cast<float>(l.vars.i) / static_cast<float>(r.vars.i)); break;
                case 1: if(r.vars.f == 0) throw std::invalid_argument("Division by zero"); else return var(static_cast<float>(l.vars.i) / static_cast<float>(r.vars.f)); break;
                case 2: if(r.vars.c == 0) throw std::invalid_argument("Division by zero"); else return var(static_cast<float>(l.vars.i) / static_cast<float>(r.vars.c)); break;
                default: throw std::invalid_argument("Invalid var type for rvalue in operator+"); break;
            }
            break;
        case 1:
            switch (r.type)
            {
                case 0: if(r.vars.i == 0) throw std::invalid_argument("Division by zero"); else return var(static_cast<float>(l.vars.f) / static_cast<float>(r.vars.i)); break;
                case 1: if(r.vars.f == 0) throw std::invalid_argument("Division by zero"); else return var(static_cast<float>(l.vars.f) / static_cast<float>(r.vars.f)); break;
                case 2: if(r.vars.c == 0) throw std::invalid_argument("Division by zero"); else return var(static_cast<float>(l.vars.f) / static_cast<float>(r.vars.c)); break;
                default: throw std::invalid_argument("Invalid var type for rvalue in operator+"); break;
            }
            break;
        case 2:
            switch (r.type)
            {
                case 0: if(r.vars.i == 0) throw std::invalid_argument("Division by zero"); else return var(static_cast<float>(l.vars.c) / static_cast<float>(r.vars.i)); break;
                case 1: if(r.vars.i == 0) throw std::invalid_argument("Division by zero"); else return var(static_cast<float>(l.vars.c) / static_cast<float>(r.vars.f)); break;
                case 2: if(r.vars.i == 0) throw std::invalid_argument("Division by zero"); else return var(static_cast<float>(l.vars.c) / static_cast<float>(r.vars.c)); break;
                default: throw std::invalid_argument("Invalid var type for rvalue in operator+"); break;
            }
            break;
        default:
            throw std::invalid_argument("Invalid var type for lvalue in operator+");
            break;
    }
}


