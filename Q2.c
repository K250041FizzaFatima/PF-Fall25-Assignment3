#include<stdio.h>

 int CalculateFuel(int fuel, int consumption, int recharge, int solarBonus, int planet, int totalPlanets){
 if(fuel<=0 || planet>totalPlanets)
 return fuel;
 
 fuel=fuel-consumption;
 if(planet%4==0)
 fuel=fuel+solarBonus;
 
 int isgravitationalzone=0;
 if(isgravitationalzone)
 fuel=fuel+recharge;
 
 printf("Planet %d: Fuel Remaining = %d\n", planet, fuel);
 return CalculateFuel(fuel, consumption, recharge, solarBonus, planet+1, totalPlanets);
}
int main(){
	int fuel, consumption, recharge, solarBonus, planet, totalPlanets;

    scanf("%d", &fuel);
    scanf("%d", &consumption);
    scanf("%d", &recharge);
    scanf("%d", &solarBonus);
    scanf("%d", &planet);
    scanf("%d", &totalPlanets);

    fuel = CalculateFuel(fuel, consumption, recharge, solarBonus, planet, totalPlanets);

    return 0;
}
