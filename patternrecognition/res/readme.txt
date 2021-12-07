/**********************************************************************
 *  Mönsterigenkänning readme.txt
 **********************************************************************/

/**********************************************************************
 *  Empirisk    Fyll i tabellen nedan med riktiga körtider i sekunder
 *  analys      när det känns vettigt att vänta på hela beräkningen.
 *              Ge uppskattningar av körtiden i övriga fall.
 *
 **********************************************************************/
    
      N       brute       sortering
 ----------------------------------
    150		  30ms		  50ms
    200		  70ms		  65ms
    300		  110ms		  90ms
    400		  130ms		  100ms
    800		  480ms		  150ms
   1600		  3700ms	  270ms
   3200		  29000ms	  660ms
   6400		  247102ms	  2950ms
  12800		  1677249ms	  13200ms
  
such wow


/**********************************************************************
 *  Teoretisk   Ge ordo-uttryck för värstafallstiden får programmen som
 *  analys      en funktion av N. Ge en kort motivering.
 *
 **********************************************************************/

Brute: O(n⁴) för att funktionen består av 4st nestlade for loopar. Den yttersta körs totalt n gånger. De nestlade körs totalt n / 2 - k gånger. Alla tillsammans blir O(n⁴).

Sortering: n² log(n), för att vi gör n gånger sorteringen
