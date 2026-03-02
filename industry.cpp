#include "industry.h"

using namespace list;
using namespace industry;

//la struct st_Dipendency rappresenta gli archi e quindi le dipendenze
struct st_Dipendency{
    Elem label;
    st_Dipendency* next;
}; typedef st_Dipendency* Dipendency;

//la struct st_Industry rappresenta gli item presenti nell'industria
struct industry::st_Industry{
    Elem label;
    int quantity;
    Dipendency adjList;
    Industry next;
};

const Industry emptyIndustry = nullptr;

// Crea e restituisce un'istanza vuota di Industry.
Industry industry::createEmptyIndustry(){
    return emptyIndustry;
}

// Inserisce un nuovo basic item di nome 'name' nell'industria.
// Se esiste gia' un item con quel nome, la funzione restituisce false e non fa nulla.
// Altrimenti inserisce l'item e restituisce true.
// Si assume che, quando viene inserito un basic item, la quantita iniziale sia 0.
bool industry::insertBasicItem(Industry& indus, std::string name){
    if(isPresentItem(indus, name)) return false;

    Industry newElem=new st_Industry;
    newElem->label=name;
    newElem->quantity=0;
    newElem->adjList=nullptr;
    newElem->next=emptyIndustry;

    if(indus==emptyIndustry){
        indus=newElem;
        return true;
    }

    Industry current=indus;
    while(current->next!=emptyIndustry){
        current=current->next;
    }

    current->next=newElem;
    return true;
}

// Inserisce un nuovo item di nome 'name' nell'industria.
// 'components' e' un array NON VUOTO di lunghezza 's' che contiene i nomi degli item
// da cui dipende il nuovo item.
// Se esiste gia' un item con quel nome, la funzione restituisce false e non fa nulla.
// Se uno qualsiasi degli item indicati in 'components' non esiste nell'industria,
// la funzione restituisce false e non fa nulla.
// Altrimenti inserisce l'item e restituisce true.
bool industry::insertItem(Industry& indus, std::string name, std::string* components, size_t s){
    if(indus==emptyIndustry || s==0) return false;
    if(isPresentItem(indus, name)) return false;
    
    Industry newElem=new st_Industry;
    newElem->label=name;
    newElem->quantity=0;
    newElem->next=emptyIndustry;
    newElem->adjList=nullptr;

    for(size_t i=0; i<s; i++){
        if(!isPresentItem(indus, components[i])) return false;

        Dipendency newDep=new st_Dipendency;
        newDep->label=components[i];
        newDep->next=nullptr;

        if(newElem->adjList==nullptr){
            newElem->adjList=newDep;
        }else{
            Dipendency adjlist=newElem->adjList;
            while(adjlist->next!=nullptr){
                adjlist=adjlist->next;
            }
            adjlist->next=newDep;
        }
    }

    Industry current=indus;
    while(current->next!=emptyIndustry){
        current=current->next;
    }

    current->next=newElem;
    return true;
}

// Restituisce true se esiste un item con il nome 'name' nell'industria, false altrimenti.
bool industry::isPresentItem(const Industry& indus, std::string name){
    if(indus==emptyIndustry) return false;
    if(name=="") return false;

    Industry current=indus;

    while(current!=emptyIndustry){
        if(current->label==name) return true;
        current=current->next;
    }
    return false;
}

//funzione per deallocare memoria lista di adiacenza
void removeAdjList(Dipendency vertex){
    Dipendency current=vertex;
    while(current!=nullptr){
        Dipendency next=current->next;
        delete current;
        current=next;
    }
    return;
}

// Rimuove l'item di nome 'name' dall'industria.
// Se esiste almeno un altro item che dipende direttamente o indirettamente da 'name',
// verra' rimosso anche quello.
// Se non esiste un item con quel nome, la funzione restituisce false e non fa nulla.
// Altrimenti, rimuove l'item (e quelli dipendenti) e restituisce true.
bool industry::removeItem(Industry& indus, std::string name){
    if(!isPresentItem(indus, name)) return false;

    Industry current=indus;
    Industry prev=emptyIndustry;

    //creo lista di dipendenze dirette e indirette per vedere quali item eliminare
    List toRemove=createEmpty();
    listNeededByChain(indus, name, toRemove);

    //cerco l'item di nome name per eliminarlo
    //nel controllo del while ometto la condizione current!=emptyindustry perchè si sa per certo che l'item è presente grazie alla funzione isPresent
    while(current->label!=name){
        prev=current;
        current=current->next;
    }

    if(prev==emptyIndustry){
        removeAdjList(current->adjList);
        
        indus=current->next;
        delete current;
        current=emptyIndustry;
    }else{
        removeAdjList(current->adjList);
        
        prev->next=current->next;
        delete current;
        current=emptyIndustry;
    }

    //elimino tutti gli altri
    for(int i=0; i<toRemove.size; i++){
        current=indus;
        prev=emptyIndustry;
        
        while(current->label!=toRemove.list[i]){
            prev=current;
            current=current->next;
        }
        
        if(prev==emptyIndustry){
            removeAdjList(current->adjList);
            
            indus=current->next;
            delete current;
            current=emptyIndustry;
        }else{
            removeAdjList(current->adjList);
            
            prev->next=current->next;
            delete current;
            current=emptyIndustry;
        }
    }
    return true;
}

// Aumenta o diminuisce la quantita dell'item di base di nome 'name' di un valore 'v'.
// Se 'v' e' negativo e la quantita corrente e' Q, la nuova quantita sara' max(Q + v, 0).
// La quantita non puo' mai diventare negativa.
// Se non esiste un basic item con quel nome, la funzione restituisce false e non fa nulla.
// Altrimenti restituisce true.
bool industry::addBasicItem(Industry& indus, std::string name, int v){
    if(!isPresentItem(indus, name)) return false;

    Industry current=indus;
    //nel controllo del while ometto la condizione current!=emptyindustry perchè si sa per certo che l'item è presente grazie alla funzione isPresent
    while(current->label!=name){
        current=current->next;
    }

    int sum=current->quantity+v;
    if(sum<0){
        current->quantity=0;
    }else{
        current->quantity=sum;
    }
    return true;
}

// Riempie la lista 'lres' (in ordine lessicografico) con i nomi degli item
// da cui l'item di nome 'name' dipende direttamente.
// Se l'item non esiste, la funzione restituisce false e imposta 'lres' a nullptr.
// Altrimenti restituisce true.
bool industry::listNeed(const Industry& indus, std::string name, list::List& lres){
    if(!isPresentItem(indus, name)){
        clear(lres);
        return false;
    } 

    Industry current=indus;
    //nel controllo del while ometto la condizione current!=emptyindustry perchè si sa per certo che l'item è presente grazie alla funzione isPresent
    while(current->label!=name){
        current=current->next;
    }

    Dipendency currAdjlist=current->adjList;
    while(currAdjlist!=nullptr){
        int ind=0;
        while(ind<lres.size && list::get(ind, lres)<currAdjlist->label){
            ind++;
        }

        list::add(ind, currAdjlist->label, lres);
        currAdjlist=currAdjlist->next;
    }
    return true;
}

// Riempie la lista 'lres' (in ordine lessicografico) con i nomi degli item
// che dipendono direttamente dall'item di nome 'name'.
// Se l'item non esiste, la funzione restituisce false e imposta 'lres' a nullptr.
// Altrimenti restituisce true.
bool industry::listNeededBy(const Industry& indus, std::string name, list::List& lres){
    if(!isPresentItem(indus, name)){
        clear(lres);
        return false;
    } 

    Industry current=indus;

    while(current!=emptyIndustry){
        Dipendency currAdjlist=current->adjList;

        while(currAdjlist!=nullptr){
            if(currAdjlist->label==name){
                int ind=0;
                while(ind<lres.size && list::get(ind, lres)<current->label){
                    ind++;
                }
                list::add(ind, current->label, lres);
            }
            currAdjlist=currAdjlist->next;
        }
        current=current->next;
    }
    return true;
}

//funzione ausiliaria di listNeededByChain
void listNeededByChainAux(const Industry& indus, std::string name, list::List& lres){
    List dirDep=createEmpty();
    listNeededBy(indus, name, dirDep);
    //per ogni elemento dipendente devo verificare che non ci sia, in caso lo aggiungo a lres
    for(int i=0; i<dirDep.size; i++){
        std:: string dep=list::get(i, dirDep);

        bool found=false;
        //vedo se è già presente
        for(int j=0; j<lres.size; j++){
            if(list::get(j, lres)==dep){
                found=true;
            }
        }
        //se non è presente faccio l'inserimento ordinato
        if(!found){
            int ind=0;
            while(ind<lres.size && list::get(ind, lres)<dep){
                ind++;
            }
            list::add(ind, dep, lres);

            listNeededByChainAux(indus, dep, lres);
        }
    }
}

// Riempie la lista 'lres' (in ordine lessicografico) con i nomi degli item
// che dipendono (direttamente o indirettamente) dall'item di nome 'name'.
// Esempio: se o1 dipende da o2 e o2 dipende da o3,
// allora listNeededByChain("o3") restituira' o2 e o1.
// Se invece si usa listNeededBy("o3"), la lista non includera' o1
// perche' non dipende direttamente da o3.
// Se l'item non esiste, la funzione restituisce false e imposta 'lres' a nullptr.
// Altrimenti restituisce true.
bool industry::listNeededByChain(const Industry& indus, std::string name, list::List& lres){
    if(!isPresentItem(indus, name)){
        clear(lres);
        return false;
    } 

    listNeededByChainAux(indus, name, lres);

    return true;
}

//funzione ausiliaria che resituisce la quantità di un basic item necessario a fare un item
unsigned basicItemNeeded(const Industry& indus, std::string name){
    Industry current=indus;
    //nel controllo del while ometto la condizione current!=emptyindustry perchè si sa per certo che l'item è presente grazie alla funzione isPresent
    while(current->label!=name){
        current = current->next;
    }
    //se è un basic item resituisco 1
    if(current->adjList==nullptr){
        return 1; 
    }
    //se è un complex item si calcolano ricorsivamente le unità richieste
    List dep=createEmpty();
    listNeed(indus, name, dep);

    unsigned tot=0;
    for(int i=0; i<dep.size; i++){
        unsigned unit=basicItemNeeded(indus, list::get(i, dep));
        tot=tot+unit;
    }
    return tot;
}

//funzione ausiliaria per determinare quanta quantità di item di nome 'name' si può fare
unsigned howManyItemAux(const Industry& indus, std::string name){
    Industry current=indus;
    //nel controllo del while ometto la condizione current!=emptyindustry perchè si sa per certo che l'item è presente grazie alla funzione isPresent
    while(current->label!=name){
        current=current->next;
    }

    //se è un basic item restituisco la quantità
    if(current->adjList==nullptr){
        return current->quantity;
    }
    //se è un complex item calcolo quanti se ne può produrre
    //pongo min a -1 come valore arbitrario per inizializzare la variabile (se inizializzata a 0 sarebbe impossibile sostituire il valore e restituirebbe sempre 0)
    unsigned min=-1;
    current=indus;

    while(current!=emptyIndustry){
        if(current->adjList==nullptr){
            unsigned unitNeeded=basicItemNeeded(indus, name);

            if(unitNeeded>0){
                unsigned howMany=current->quantity/unitNeeded;
                if(howMany<min){
                    min=howMany;
                }
            }
        }
        current=current->next;
    }
    return min;
}

// Calcola e memorizza in 'res' il numero massimo di item di nome 'name'
// che si possono costruire con le quantita attualmente disponibili dei basic item.
// Se l'item non esiste, la funzione restituisce false e imposta 'res' a 0.
// Altrimenti restituisce true.
bool industry::howManyItem(const Industry& indus, std::string name, unsigned& res){
    if(!isPresentItem(indus, name)){
        res=0;
        return false;
    } 
  
    res=howManyItemAux(indus, name);
    return true;
}