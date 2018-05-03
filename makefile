CC 		 = g++ -std=c++11

CPPFLAGS += -g
CPPFLAGS += -lGL
CPPFLAGS += -lglut
CPPFLAGS += -I${INCDIR}

INCDIR	 = hpp/

OBJDIR	 = obj/

SRCDIR	 = cpp/

SOURCES	= Systems.cpp
SOURCES	+= Types.cpp
SOURCES	+= ObjectBase.cpp
SOURCES	+= SystemBase.cpp
SOURCES	+= EntetyBase.cpp
SOURCES	+= Transform.cpp
SOURCES	+= GameObject.cpp
SOURCES	+= OpenGLRenderer.cpp
SOURCES	+= RendererBase.cpp
SOURCES	+= MeshData.cpp


INCTEXT +=\#ifndef _${name}\\n\#define _${name}\\n\\n
INCTEXT +=\\nclass ${name}\\n{\\npublic:
INCTEXT +=\\n	${name}();
INCTEXT +=\\n	~${name}();
INCTEXT +=\\n};
INCTEXT +=\\n\\n\#endif

SRCTEXT +=\#include \"${name}.hpp\"\\n
SRCTEXT +=\\n${name}::${name}()\\n{\\n\\n}
SRCTEXT +=\\n\\n${name}::~${name}()\\n{\\n\\n}

OBJECTS += $(SOURCES:%.cpp=$(OBJDIR)%.o)

#INCLUDES += $(SOURCES:%.cpp=$(OBJDIR)%.hpp)

OUT		 = gra

NOW := $(shell date +"%c" | tr ' :' '__')

#################################################################################

__Start__: $(SOURCES) $(OUT)
	./${OUT}

$(OUT): $(OBJECTS)
	$(CC) -o $@ $(CPPFLAGS) $(OBJECTS) $(SRCDIR)main.cpp 

$(SOURCES): $(INCDIR)$(@:%.cpp=%.hpp) $(SRCDIR)$@
	$(CC) -c $(CPPFLAGS) $(SRCDIR)$@ -o $(OBJDIR)$(@:%.cpp=%.o)

test:
	@$(MAKE) ${OUT} -B
	@$(MAKE) r

clean: 
	rm -f $(OUT) $(OBJECTS)

r:
	./${OUT}	

gdb:
	@$(MAKE) ${OUT}
	@$(MAKE) r
	gdb ${OUT}

backup: b -B

b:
	mkdir backup/$(NOW)
	cp -r $(INCDIR) backup/$(NOW)/$(INCDIR)
	cp -r $(SRCDIR) backup/$(NOW)/$(SRCDIR)
	cp makefile backup/$(NOW)/makefile
	cp $(OUT) backup/$(NOW)/$(OUT)
	@echo "\nBackup succesfully made in: ${NOW}\n"

class:
	@echo "${INCTEXT}"> $(INCDIR)/${name}.hpp
	@echo "${SRCTEXT}"> $(SRCDIR)/${name}.cpp


prepare:
	sudo apt-get install freeglut3-dev
