CXX = g++
CXXFLAGS = -std=c++14 -Wall -Wextra -O2 -Iinclude
SRCDIR = src
BUILDDIR = build
INCDIR = include
TARGET = $(BUILDDIR)/zoo_management
SOURCES = $(wildcard $(SRCDIR)/*.cpp)
OBJECTS = $(SOURCES:$(SRCDIR)/%.cpp=$(BUILDDIR)/%.o)

.PHONY: all clean run dirs

all: dirs $(TARGET)

dirs:
	mkdir -p $(BUILDDIR)

$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $(TARGET)

$(BUILDDIR)/%.o: $(SRCDIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILDDIR)

run: $(TARGET)
	./$(TARGET)

# Dependencies
$(BUILDDIR)/main.o: $(SRCDIR)/main.cpp $(INCDIR)/Zoo.h
$(BUILDDIR)/Animal.o: $(SRCDIR)/Animal.cpp $(INCDIR)/Animal.h
$(BUILDDIR)/Dog.o: $(SRCDIR)/Dog.cpp $(INCDIR)/Dog.h $(INCDIR)/Animal.h
$(BUILDDIR)/Cat.o: $(SRCDIR)/Cat.cpp $(INCDIR)/Cat.h $(INCDIR)/Animal.h
$(BUILDDIR)/Lion.o: $(SRCDIR)/Lion.cpp $(INCDIR)/Lion.h $(INCDIR)/Animal.h
$(BUILDDIR)/Bird.o: $(SRCDIR)/Bird.cpp $(INCDIR)/Bird.h $(INCDIR)/Animal.h
$(BUILDDIR)/Zoo.o: $(SRCDIR)/Zoo.cpp $(INCDIR)/Zoo.h $(INCDIR)/Animal.h $(INCDIR)/Dog.h $(INCDIR)/Cat.h $(INCDIR)/Lion.h $(INCDIR)/Bird.h