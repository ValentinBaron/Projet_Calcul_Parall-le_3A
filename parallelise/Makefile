CXX = mpic++
CXXFLAGS = -Wall

exec: main.o bicgstab.o prod_matvec.o fonctions.o parametres.o charge.o 
	$(CXX) main.o bicgstab.o prod_matvec.o fonctions.o parametres.o charge.o -o exec

main.o: main.cpp bicgstab.h fonctions.h parametres.h
	$(CXX) $(CXXFLAGS) -c main.cpp

bicgstab.o: bicgstab.cpp bicgstab.h prod_matvec.h parametres.h
	$(CXX) $(CXXFLAGS) -c bicgstab.cpp

prod_matvec.o: prod_matvec.cpp prod_matvec.h fonctions.h parametres.h
	$(CXX) $(CXXFLAGS) -c prod_matvec.cpp

fonctions.o: fonctions.cpp fonctions.h parametres.h
	$(CXX) $(CXXFLAGS) -c fonctions.cpp

parametres.o: parametres.cpp parametres.h
	$(CXX) $(CXXFLAGS) -c parametres.cpp

charge.o: charge.cpp charge.h
	$(CXX) $(CXXFLAGS) -c charge.cpp

clean:
	rm -f *.o exec