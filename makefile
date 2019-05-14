OUT		  	= $(shell basename $(CURDIR))
EXTENSION 	= .out
PREFIX 		= 
CC 		  	= g++ -std=c++11

CPPFLAGS 	= -g -rdynamic -I/usr/include/freetype2 -I/usr/include/freetype2/freetype -IExternalLibs/glm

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
DEPS 		+= 	../02_Common/01_C-Logger
DEPS 		+= 	../02_Common/03_UdpSocket
DEPS 		+=	../02_Common/05_EventSystem
DEPS 		+= 	Image
DEPS_INC	= 	$(addprefix -I,$(shell find $(DEPS) -type d | grep inc))
DEPS_OBJ	= 	$(addsuffix /obj/*,$(DEPS))


#################################################################################

__Start__: $(SOURCES) $(OUT) libs

$(OUT):
	$(CC) -o $(PREFIX)$@$(EXTENSION) $(CPPFLAGS) $(INCSTRUCTURE) $(HEADER_DEPS) $(DEPS_INC) $(DEPS_OBJ) $(OBJDIR)* $(DEPOBJ) main.cpp $(DEPGL) -lpthread -lfreetype -Iglm 

l:
	$(DEPS_INC)

$(SOURCES): $(INCDIR)$(@.hpp) $(SRCDIR)$@
	$(CC) -c $(CPPFLAGS) $(INCSTRUCTURE) $(HEADER_DEPS) $(DEPS_INC) $(DEPGL) $(@).cpp -o $(OBJDIR)$(notdir $@).o $(DEPGL) -lpthread -lfreetype -Iglm 
	
test:
	@$(MAKE) ${OUT} -B
	@$(MAKE) r

clean: 
	rm -f $(OUT)$(EXTENSION) $(OBJDIR)*
	rm -f lib$(OUT).a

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


lib: CC += -fPIC
lib: DEPOBJ += -shared
lib: EXTENSION = .so
lib: PREFIX = lib
lib: __Start__
	cp lib$(OUT).so /usr/local/lib/lib$(OUT).so

libs: CC += -fPIC
libs:
	rm -f lib$(OUT).a
	ar rcs lib$(OUT).a  Image/obj/* $(OBJDIR)* 

all: $(DEPS) __Start__
