OUT		  	= $(shell basename $(CURDIR))
CC 		  	= g++ -std=c++11

CPPFLAGS 	= -I/usr/include/freetype2 -I/usr/include/freetype2/freetype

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

HEADER_DEPS += 	-I./libs/libjpeg-turbo
HEADER_DEPS += 	-I./libs/glm/
#DEPS 		+= 	../02_Common/01_C-Logger
#DEPS 		+= 	../02_Common/03_UdpSocket
#DEPS 		+=	../02_Common/05_EventSystem
DEPS 		+= 	modules
DEPS_INC	= 	$(addprefix -I,$(shell find $(DEPS) -type d | grep inc))
DEPS_OBJ	= 	$(addsuffix /obj/*,$(DEPS))

#STATIC_LINK	= ./libs/libjpeg-turbo/build/libturbojpeg.a

#################################################################################

__Start__:
	make debug
	make release

all:
	./prebuild.sh
	make debug
	make release

debug: CC 			+= -g -DLOG_LEVEL=DebugLevel::ALL
#debug: CC 			+= -DPROFILER_ACTIVE
debug: BUILDPATH 	= build/dbg/
debug: OBJDIR 		= build/dbg/obj/
debug: OBJECTS 		= $(SOURCES:%.cpp=$(OBJDIR)%.o)
debug: STATIC_LINK	= $(BUILDPATH)lib/*.a
debug: $(SOURCES) $(OUT) 
	ar rcs build/dbg/lib/lib$(OUT).a build/dbg/obj/*.o

release: CC 			+= -O3 -DLOG_LEVEL=DebugLevel::INFO -DNOTRACE
release: BUILDPATH 		= build/rel/
release: OBJDIR 		= build/rel/obj/
release: OBJECTS 		= $(SOURCES:%.cpp=$(OBJDIR)%.o)
release: STATIC_LINK	= $(BUILDPATH)lib/*.a
release: $(SOURCES) $(OUT) 
	ar rcs build/rel/lib/lib$(OUT).a build/rel/obj/*.o


$(OUT):
	$(CC) -o $(BUILDPATH)$@.out $(CPPFLAGS) $(INCSTRUCTURE) $(HEADER_DEPS) $(DEPS_INC) $(OBJDIR)* main.cpp $(DEPGL) $(STATIC_LINK) -lpthread -lfreetype -Iglm 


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
