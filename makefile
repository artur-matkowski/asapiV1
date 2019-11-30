OUT		  	= $(shell basename $(CURDIR))
EXTENSION 	= .out
PREFIX 		= 
CC 		  	= g++ -std=c++11 -g

CPPFLAGS 	= -I/usr/include/freetype2 -I/usr/include/freetype2/freetype -IExternalLibs/glm

INCDIR	 	= inc/
OBJDIR	 	= obj/
INSTALLDIR	= /usr/local/bin/

SRCDIR	 	= src/
SOURCES		= $(shell find $(SRCDIR) -type f | grep cpp | cut -f 1 -d '.')
DIRSTRUCTURE = $(shell find $(INCDIR) -type d)
INCSTRUCTURE = $(patsubst %, -I%, $(DIRSTRUCTURE))

DEPGL 		= -lGL -lGLU -lpng -lglut -lGLEW 

OBJECTS 	= $(SOURCES:%.cpp=$(OBJDIR)%.o)
OBJECTS2 	= $(patsubst %, %.o, $(SOURCES))
OBJECTS 	= $(OBJECTS2:%.cpp=$(OBJDIR)%.o)

#INCLUDES += $(SOURCES:%.cpp=$(OBJDIR)%.hpp)

HEADER_DEPS += 	-IExternalLibs
HEADER_DEPS += 	-I./ExternalLibs/libjpeg-turbo
DEPS 		+= 	../02_Common/01_C-Logger
DEPS 		+= 	../02_Common/03_UdpSocket
DEPS 		+=	../02_Common/05_EventSystem
DEPS 		+= 	Image
DEPS_INC	= 	$(addprefix -I,$(shell find $(DEPS) -type d | grep inc))
DEPS_OBJ	= 	$(addsuffix /obj/*,$(DEPS))

STATIC_LINK		= ./ExternalLibs/libjpeg-turbo/build/libturbojpeg.a

#################################################################################

debug: CC += -g
debug: $(SOURCES) $(OUT)

release: CC += -O3
release: $(SOURCES) $(OUT)

$(OUT):
	$(CC) -o $(PREFIX)$@$(EXTENSION) $(CPPFLAGS) $(INCSTRUCTURE) $(HEADER_DEPS) $(DEPS_INC) $(DEPS_OBJ) $(OBJDIR)* $(DEPOBJ) main.cpp $(DEPGL) $(STATIC_LINK) -lpthread -lfreetype -Iglm 

l:
	$(DEPS_INC)

$(SOURCES): $(INCDIR)$(@.hpp) $(SRCDIR)$@
	$(CC) -c $(CPPFLAGS) $(INCSTRUCTURE) $(HEADER_DEPS) $(DEPS_INC) $(DEPGL) $(@).cpp -o $(OBJDIR)$(notdir $@).o $(DEPGL) -lpthread -lfreetype -Iglm 
	
test:
	@$(MAKE) ${OUT} -B
	@$(MAKE) r

clean: 
	rm -f $(OUT)$(EXTENSION) $(OBJDIR)*

r:
	./${OUT}	

gdb:
	@$(MAKE) ${OUT}
	@$(MAKE) r
	gdb ${OUT}

install:
	sudo apt install freeglut3-dev libpng g++ libfreetype6 libfreetype6-dev
	@$(MAKE) ${OUT}
	sudo mv ${OUT} ${INSTALLDIR}

$(DEPS): 
	+$(MAKE) -C $(DEPS)

all: $(DEPS) __Start__
