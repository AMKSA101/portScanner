CXX := c++
CXXFLAGS := -Wall -Wextra -Werror -O2

SRCS := main.cpp

OBJDIR := obj
OBJS := $(addprefix $(OBJDIR)/, $(SRCS:.cpp=.o))

TARGET := portScanner

all : $(TARGET)

$(TARGET) : $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(OBJDIR)/%.o : %.cpp | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJDIR) :
	mkdir -p $(OBJDIR)

clean :
	rm -rf $(OBJDIR)

fclean : clean
	rm -f $(TARGET)

re : fclean all

.PHONY : re