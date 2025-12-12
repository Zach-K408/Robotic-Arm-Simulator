#ifndef USER_INPUT
#define USER_INPUT

/*********************************** INCLUDES ********************************/
#include "Model.h"

/****************************** FUNCTION DEFINITIONS *************************/

// Converts an Enum to constant char pointer. 
const char* EnumToString(ElbowConfiguration E);

/*************************************** CLASS DEFINITIONS *******************/
namespace UserInput {

  class Object {
    protected:
      Model &model;

    public:
      // Constructor that intializes class object and reference to model.
      Object(Model &m) : model(m) {};

      // Virtual method to add a widget to the main window.
      virtual void Add() {};

      // Virtual method to feedback a widget to the main window.
      virtual void Feedback() {};

      // Method to align an item to the right with the previous line.
      void AlignRight(const char *Text);
  };

  class EndEffector : public Object {
    private: 
      bool submitted;

    public:
      // Constructor that intializes a EndEffector object and calls the base
      // class constructor.
      EndEffector(Model &m) : Object(m), submitted(false) {};

      // Method that adds an end-effector widget to the main window.
      void Add() override;   

      // Method that provides feedback about the end-effector widget to the 
      // user on the main window.
      void Feedback() override;
  };

  class Simulation : public Object { 
    private: 
      bool submitted;

    public:
      // Constructor that intializes a Simulation object and calls the base
      // class constructor.
      Simulation(Model &m) : Object(m), submitted(false) {};

      // Method that adds an simulation widget to the main window.
      void Add() override;

      // Method that provides feedback about the simulation widget to the user
      // on the main window.
      void Feedback() override;
  };

  class Configuration : public Object {
    private: 
      bool ElbowUp;

    public:
      // Constructor that intializes a Configuration object and calls the base
      // class constructor.
      Configuration(Model &m) : Object(m), ElbowUp(true) {};

      // Method that adds an simulation widget to the main window.
      void Add() override;

      // Method that provides feedback about the configuration widget to the
      // user on the main window.
      void Feedback() override;
  };
  
  class Start : public Object {
    private:
      bool submitted;

    public:
      // Constructor that intializes a Configuration object and calls the base
      // class constructor.
      Start(Model &m) : Object(m), submitted(false) {};

      // Method that adds a start button to the main window.
      void Add() override;
  };

  class Window {
    private:
      double width;
      double height;
      EndEffector E; 
      Simulation S;
      Configuration C;
      Start SS;
      Model &model;
    
    public:
      // Constructor that intializes a window object, a reference to the model,
      // and the objects used to add widgets to the main window.
      Window(Model& m) : model(m), E(m), S(m), C(m), SS(m) {};
      
      // Method that calls class methods to add widgets to the main window.
      void Run();
  };
}

#endif
