#include <iostream>
#include <string>
#include <vector>
#define TIMETOY 5
#define TIMEBOOK 2
#define TIMECANDY 3

class Gift {
    private:
      std::string name;
      double weight;
    public:
      Gift(std::string name, double weight) : name(name), weight(weight){}
      std::string get_name() const {
         return name;
      }

      double get_weight() const {
        return weight;
      }

      virtual void describe() = 0;
      virtual int wrappingTime() = 0;
      virtual ~Gift() = default;
};

class Toy : public Gift {
    private:
      bool needsBatteries = true;
    public:
      Toy(std::string name, double weight, bool needsBatteries) 
         : Gift(name, weight), needsBatteries(needsBatteries) {}
      bool get_bat() {
         return needsBatteries;
      }
      int wrappingTime() override {
         return TIMETOY;
      }
      void insertBatteries() {
        std::cout << "Batteries inserted into " << get_name() << std::endl;
      }
      void describe() override {
         std::cout << "Name of toy is " << get_name() <<std::endl;
         std::cout << "Weight is " << get_weight() << std::endl;
         std::cout << "Batery Need: " << needsBatteries << std::endl;
      }
};

class Book : public Gift {
    private:
      int pages;
    public:
      Book(std::string name, double weight, int pages): Gift(name, weight), pages(pages){}
      int wrappingTime() override {
         return TIMEBOOK;
      }

      int getPages() const {
        return pages;
      }

      void describe() override {
         std::cout << "Name is: " << get_name() << std::endl;  
         std::cout << "Weight is: " << get_weight() << std::endl;
         std::cout << "Pages = " << pages << std::endl;
      }
};

class Candy : public Gift {
    private: 
     bool containsNuts = true;
    public:
     Candy(std::string name, double weight, bool containsNuts)
          : Gift(name, weight), containsNuts(containsNuts){}
     int wrappingTime() override {
        return TIMECANDY;
     } 
     
     bool get_nut() const {
        return containsNuts;
     }
     void describe () override {
       std::cout << "Name is: " << get_name() << std::endl;  
       std::cout << "Weight is: " << get_weight() << std::endl;
       std::cout << "Nuts: " << containsNuts;

     } 
     void addWarningSticker() {
        std::cout << "Warning" << std::endl;
     }

};

class MusicalToy: public Toy {
   public:
     MusicalToy(std::string name, double weight, bool needsBatteries)
           :Toy(name, weight, needsBatteries){}

     void playMelody() {
        std::cout << get_name() << "is playing" << std::endl;
     }
};
int main()
{
    std::vector<Gift*> g;
    g.push_back(new Toy("Robot", 1.5, true));
    g.push_back(new Toy("Car", 0.8, false));
    g.push_back(new Book("C++ Progtamming", 1.2, 350));
    g.push_back(new Book("Algorithms", 0.9, 420));
    g.push_back(new Candy("Chocolate", 0.5, true));
    g.push_back(new Candy("Lollipop", 0.2, false));
    g.push_back(new MusicalToy("Piano", 1.0, true));

    double total_weight = 0;
    double total_time = 0;
    int total_count = 0;
    double sled_weight = 0;
    const double MAX = 3.0;
    for (Gift* gift : g) {
      gift->describe(); 
      total_weight += gift->get_weight();
      total_time += gift->wrappingTime(); 

      Toy* toy = dynamic_cast<Toy*>(gift);
      if (toy != nullptr) {
        if (toy->get_bat()) {
          toy->insertBatteries();
        }
      }

      Book* book = dynamic_cast<Book*>(gift);
      if (book != nullptr) {
        total_count += book->getPages();
      }

      Candy* candy = dynamic_cast<Candy*>(gift);
      if (candy != nullptr) {
        if (candy->get_nut()) {
           candy->addWarningSticker();
        }
      }

      MusicalToy* musical = dynamic_cast<MusicalToy*>(gift);
      if (musical != nullptr) {
         musical->playMelody();
      }
      
      if (sled_weight + gift->get_weight() <= MAX) {
         sled_weight += gift->get_weight();
      }
      else {
        std::cout << gift->get_name() << " will wait for the next trip" << std::endl;
      }
   }
   
   std::cout << "Total weight: " << total_weight << std::endl;
   std::cout << "Total time: " << total_time << std::endl;
   
}
