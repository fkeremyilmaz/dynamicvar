#include <iostream>
#include <stdexcept>

class var
{
    public:
    
    int type;

    union variables
    {
        int i;
        float f;
        char c;
    };
    variables vars = {};
    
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
    int operator+ (int i)
    {
        return this -> vars.i + i;
    }
    float operator+ (float f)
    {
        return this -> vars.f+ f;
    }
    int operator+ (char c)
    {
        return this -> vars.c + c;
    }
    var operator+ (const var& v)
    {
        var a;

        switch(this -> type)
        {
            case 0:
                /*switch (v.type)
                {
                    case 0:
                        a.type = 0;
                        a.vars.i = this -> vars.i + v.vars.i;
                        return a;
                        break;
                    case 1:
                        a.type = 1;
                        a.vars.f = static_cast<float>(this -> vars.i) + v.vars.f;
                        return a;
                        break;
                    case 2:
                        a.type = 0;
                        a.vars.i = this -> vars.i + static_cast<int>(v.vars.c);
                        return a;
                        break;
                    default:
                        return *this;
                        break;
                }*/
                switch(v.type)
                {
                    case 0: return var(this -> vars.i + v.vars.i); break;
                    case 1: return var(static_cast<float>(this -> vars.i) + v.vars.f); break;
                    case 2: return var(this -> vars.i + static_cast<int>(v.vars.c)); break;
                    default: throw std::invalid_argument("Invalid var type for rvalue in operator+"); break;
                }
                break;
            case 1:
                switch (v.type)
                {
                    case 0: return var(this -> vars.f + static_cast<float>(v.vars.i)); break;
                    case 1: return var(this -> vars.f + v.vars.f); break;
                    case 2: return var(this -> vars.f + static_cast<float>(v.vars.c)); break;
                    default: throw std::invalid_argument("Invalid var type for rvalue in operator+"); break;
                    /*case 0:
                        a.type = 1;
                        a.vars.f = this -> vars.f + static_cast<float>(v.vars.i);
                        return a;
                        break;
                    case 1:
                        a.type = 1;
                        a.vars.f = this -> vars.f + v.vars.f;
                        return a;
                        break;
                    case 2:
                        a.type = 1;
                        a.vars.f = this -> vars.f + static_cast<float>(v.vars.c);
                        return a;
                        break;
                    default:
                        return *this;
                        break;*/
                }
                break;
            case 2:
                switch (v.type)
                {
                    case 0: return var(static_cast<int>(this -> vars.c) + v.vars.i); break;
                    case 1: return var(static_cast<float>(this -> vars.c) + v.vars.f); break;
                    case 2: return var(this -> vars.c + v.vars.c); break;
                    default: throw std::invalid_argument("Invalid var type for rvalue in operator+"); break;

                    /*
                    case 0:
                        a.type = 0;
                        a.vars.i = static_cast<int>(this -> vars.c) + v.vars.i;
                        return a;
                        break;
                    case 1:
                        a.type = 1;
                        a.vars.f = static_cast<float>(this -> vars.c) + v.vars.f;
                        return a;
                        break;
                    case 2:
                        a.type = 2;
                        a.vars.c = this -> vars.c + v.vars.c;
                        return a;
                        break;
                    default:
                        return *this;
                        break;*/
                }
                break;
            default:
                throw std::invalid_argument("Invalid var type for lvalue in operator+");
                break;


        }
                

        


        return a;
    }
    //int operator+()


};



