OUT		  = $(shell basename $(CURDIR))
EXTENSION = .out
PREFIX = 
CC 		  = g++ -std=c++11

CPPFLAGS += -g -rdynamic
CPPFLAGS += -Iinc
#CPPFLAGS += -I/usr/include/GL
#CPPFLAGS += -I/usr/include/GLES
CPPFLAGS += -Iinc/core
CPPFLAGS += -Iinc/materialTypes 
CPPFLAGS += -Iinc/basicComponents -lfreetype -I/usr/include/freetype2

INCDIR	 	= inc/
OBJDIR	 	= obj/
INSTALLDIR	= /usr/local/bin/

SRCDIR	 	= src/
SOURCES	= $(shell ls $(SRCDIR) | grep cpp)

CORESRCDIR	 	= src/core/
CORESOURCES	= $(shell ls $(CORESRCDIR) | grep cpp)

BASICCOMPONENTSSRCDIR	 	= src/basicComponents/
BASICCOMPONENTSSOURCES	= $(shell ls $(BASICCOMPONENTSSRCDIR) | grep cpp)

MATERIAL_SRC_DIR	 	= src/materialTypes/
MATERIAL_SOURCES		= $(shell ls $(MATERIAL_SRC_DIR) | grep cpp)

DEPGL = -lGL -lGLU -lpng -lglut -lGLEW -Iglm 
DEPOBJ = Image/obj/*
DEPOBJ += ../C-Logger/obj/*

OBJECTS += $(SOURCES:%.cpp=$(OBJDIR)%.o)
OBJECTS += $(CORESOURCES:%.cpp=$(OBJDIR)%.o)
OBJECTS += $(BASICCOMPONENTSSOURCES:%.cpp=$(OBJDIR)%.o)
OBJECTS += $(MATERIAL_SOURCES:%.cpp=$(OBJDIR)%.o)

#INCLUDES += $(SOURCES:%.cpp=$(OBJDIR)%.hpp)


#################################################################################

__Start__: $(CORESOURCES) $(BASICCOMPONENTSSOURCES) $(SOURCES) $(MATERIAL_SOURCES) $(OUT)

l:
	echo $(CORESOURCES) 

$(OUT): $(OBJECTS)
	$(CC) -o $(PREFIX)$@$(EXTENSION) $(CPPFLAGS) $(OBJECTS) $(DEPGL) $(DEPOBJ) main.cpp 


$(SOURCES): $(INCDIR)$(@:%.cpp=%.hpp) $(SRCDIR)$@
	$(CC) -c $(CPPFLAGS) $(DEPGL) $(SRCDIR)$@ -o $(@:%.cpp=$(OBJDIR)%.o)
	
$(CORESOURCES): $(INCDIR)$(@:%.cpp=%.hpp) $(CORESRCDIR)$@
	$(CC) -c $(CPPFLAGS) $(CORESRCDIR)$@ -o $(@:%.cpp=$(OBJDIR)%.o)

$(BASICCOMPONENTSSOURCES): $(INCDIR)$(@:%.cpp=%.hpp) $(BASICCOMPONENTSSRCDIR)$@
	$(CC) -c $(CPPFLAGS) $(BASICCOMPONENTSSRCDIR)$@ -o $(@:%.cpp=$(OBJDIR)%.o)


$(MATERIAL_SOURCES): $(INCDIR)$(@:%.cpp=%.hpp) $(MATERIAL_SRC_DIR)$@
	$(CC) -c $(CPPFLAGS) $(DEPGL) $(MATERIAL_SRC_DIR)$@ -o $(@:%.cpp=$(OBJDIR)%.o)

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
	sudo apt install freeglut3-dev libpng g++ libfreetype6 libfreetype6-dev
	@$(MAKE) ${OUT}
	sudo mv ${OUT} ${INSTALLDIR}

submodules:
	$(MAKE) -C ../C-Logger
	$(MAKE) -C Image

lib: CC += -fPIC
lib: DEPOBJ += -shared
lib: EXTENSION = .so
lib: PREFIX = lib
lib: __Start__
	cp lib$(OUT).so /usr/local/lib/lib$(OUT).so

libs: CC += -fPIC
libs: $(CORESOURCES) $(BASICCOMPONENTSSOURCES) $(MATERIAL_SOURCES) $(SOURCES)
	#rm lib$(OUT).a
	ar rcs lib$(OUT).a $(OBJECTS) $(DEPOBJ)

all: submodules __Start__
