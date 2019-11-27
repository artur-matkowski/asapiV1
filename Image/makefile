OUT		 = $(shell basename $(CURDIR)).out
CC 		 = g++ -std=gnu++11

CPPFLAGS += -Iinc

INCDIR	 	= inc/
OBJDIR	 	= obj/
SRCDIR	 	= src/
INSTALLDIR	= /usr/local/bin/

SOURCES	= $(shell ls $(SRCDIR))

DEPOBJ = -lGL -lGLU -lpng -lglut


OBJECTS += $(SOURCES:%.cpp=$(OBJDIR)%.o)

#INCLUDES += $(SOURCES:%.cpp=$(OBJDIR)%.hpp)

HEADER_DEPS 	= 	
DEPS 			= 	../../02_Common/01_C-Logger
DEPS_INC		= 	$(addprefix -I,$(shell find $(DEPS) -type d | grep inc))
DEPS_OBJ		= 	$(addsuffix /obj/*,$(DEPS))


STATIC_LINK		= ../ExternalLibs/libjpeg-turbo/build/libturbojpeg.a
STATIC_INC		= -I../ExternalLibs/libjpeg-turbo

#################################################################################

debug: CC += -g
debug: $(SOURCES) $(OUT)

release: CC += -O3
release: $(SOURCES) $(OUT)

l:
	echo $(SOURCES) 

$(OUT): $(OBJECTS)
	$(CC) -o $@ $(CPPFLAGS) $(OBJECTS) $(DEPS_INC) $(DEPS_OBJ) main.cpp $(DEPOBJ) $(STATIC_LINK)


$(SOURCES): $(INCDIR)$(@:%.cpp=%.hpp) $(SRCDIR)$@
	$(CC) -c $(CPPFLAGS) $(HEADER_DEPS) $(DEPS_INC) $(STATIC_INC) $(SRCDIR)$@ -o $(@:%.cpp=$(OBJDIR)%.o) $(DEPOBJ) 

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
