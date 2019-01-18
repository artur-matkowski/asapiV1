OUT		 = $(shell basename $(CURDIR)).out
CC 		 = g++ -std=c++11

CPPFLAGS += -g
CPPFLAGS += -Iinc
CPPFLAGS += -Iinc/framework

INCDIR	 	= inc/
OBJDIR	 	= obj/
INSTALLDIR	= /usr/local/bin/

SRCDIR	 	= src/
SOURCES	= $(shell ls $(SRCDIR) | grep cpp)

FRAMEWORKSRCDIR	 	= src/framework/
FRAMEWORKSOURCES	= $(shell ls $(FRAMEWORKSRCDIR) | grep cpp)

DEPGL = -lGL -lGLU -lpng -lglut -Iglm
DEPOBJ = $(DEPGL) Image/obj/*
DEPOBJ += ../C-Logger/obj/*

OBJECTS += $(FRAMEWORKSOURCES:%.cpp=$(OBJDIR)%.o)
OBJECTS += $(SOURCES:%.cpp=$(OBJDIR)%.o)

#INCLUDES += $(SOURCES:%.cpp=$(OBJDIR)%.hpp)


#################################################################################

__Start__: $(FRAMEWORKSOURCES) $(SOURCES) $(OUT)

l:
	echo $(FRAMEWORKSOURCES) 

$(OUT): $(OBJECTS)
	$(CC) -o $@ $(CPPFLAGS) $(OBJECTS) $(DEPOBJ) main.cpp 


$(FRAMEWORKSOURCES): $(INCDIR)$(@:%.cpp=%.hpp) $(FRAMEWORKSRCDIR)$@
	$(CC) -c $(CPPFLAGS) $(FRAMEWORKSRCDIR)$@ -o $(@:%.cpp=$(OBJDIR)%.o)

$(SOURCES): $(INCDIR)$(@:%.cpp=%.hpp) $(SRCDIR)$@
	$(CC) -c $(CPPFLAGS) $(DEPGL) $(SRCDIR)$@ -o $(@:%.cpp=$(OBJDIR)%.o)

test:
	@$(MAKE) ${OUT} -B
	@$(MAKE) r

clean: 
	rm -f $(OUT) $(OBJDIR)*

r:
	./${OUT}	

gdb:
	@$(MAKE) ${OUT}
	@$(MAKE) r
	gdb ${OUT}

install:
	@$(MAKE) ${OUT}
	sudo mv ${OUT} ${INSTALLDIR}

submodules:
	$(MAKE) -C ../C-Logger
	$(MAKE) -C Image

all: submodules __Start__