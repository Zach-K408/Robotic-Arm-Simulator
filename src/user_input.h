#ifndef USER_INPUT
#define USER_INPUT

class UserInput {
  private: 
    double a;
    double b;
    bool submitted;
  public:
    UserInput() : a(0.0), b(0.0), submitted(false) {}
    void RenderInputForm();   
};

#endif
