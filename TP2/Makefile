#######################################
# Makefile PBM                        #
#                                     #
# E.B.                                #
#######################################


PROG = imageFormation 


all : $(PROG) 

# Variables for file compilation
CC        =  gcc
CFLAGS    =  -g -Wall
CPPFLAGS  =  -DDEBUG
LDFLAGS   =  -g -lm

#imageFormation : imageFormation.o Util.o

imageFormation : imageFormation.o Util.o



clean :
	@rm -f *.o

cleanall : clean
	@rm -f $(PROG) 

