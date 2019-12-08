OUT		  	= $(shell basename $(CURDIR)).out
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
HEADER_DEPS += 	-I./libs/glm/
#DEPS 		+= 	../02_Common/01_C-Logger
#DEPS 		+= 	../02_Common/03_UdpSocket
#DEPS 		+=	../02_Common/05_EventSystem
DEPS 		+= 	modules
DEPS_INC	= 	$(addprefix -I,$(shell find $(DEPS) -type d | grep inc))
DEPS_OBJ	= 	$(addsuffix /obj/*,$(DEPS))

STATIC_LINK		= ./ExternalLibs/libjpeg-turbo/build/libturbojpeg.a

#################################################################################

all:
	./prebuild.sh
	make debug
	make release

debug: CC += -g -DLOG_LEVEL=DebugLevel::ALL
debug: BUILDPATH = build/dbg/
debug: OBJDIR = build/dbg/obj/
debug: OBJECTS = $(SOURCES:%.cpp=$(OBJDIR)%.o)
#debug: DEPS_OBJ		= 	$(addsuffix /build/dbg/obj/*,$(DEPS))
debug: $(SOURCES) $(OUT) 

release: CC += -O3 -DLOG_LEVEL=DebugLevel::INFO -DNOTRACE
release: BUILDPATH = build/rel/
release: OBJDIR = build/rel/obj/
release: OBJECTS = $(SOURCES:%.cpp=$(OBJDIR)%.o)
#release: DEPS_OBJ		= 	$(addsuffix /build/rel/obj/*,$(DEPS))
release: $(SOURCES) $(OUT) 


$(OUT):
	$(CC) -o $(BUILDPATH)$@ $(CPPFLAGS) $(INCSTRUCTURE) $(HEADER_DEPS) $(DEPS_INC) $(OBJDIR)* main.cpp $(DEPGL) $(STATIC_LINK) -lpthread -lfreetype -Iglm 


$(SOURCES): $(INCDIR)$(@.hpp) $(SRCDIR)$@
	$(CC) -c $(CPPFLAGS) $(INCSTRUCTURE) $(HEADER_DEPS) $(DEPS_INC) $(DEPGL) $(@).cpp -o $(OBJDIR)$(notdir $@).o $(DEPGL) -lpthread -lfreetype -Iglm 
	
test:
	@$(MAKE) ${OUT} -B
	@$(MAKE) r

clean: 
	rm -fr build/*
	./prebuild.sh --only-folders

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
