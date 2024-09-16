#######################################
# Makefile PBM                        #
#                                     #
# E.B.                                #
#######################################


PROG = imageFormationUtils 


all : $(PROG) 

# Variables for file compilation
CC        =  gcc
CFLAGS    =  -g -Wall
CPPFLAGS  =  -DDEBUG
LDFLAGS   =  -g -lm

#imageFormationUtils : imageFormationUtils.o Util.o

imageFormationUtils : imageFormationUtils.o Util.o



clean :
	@rm -f *.o

cleanall : clean
	@rm -f $(PROG) 

