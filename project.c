#include <stdio.h>

int vNo[50], vType[50], vCount = 0;      /* type: 1 = Bike, 2 = Car, 3 = Truck */
int slot[10];                            /* 0 = free, else vehicle number */
int rVeh[100], rSlot[100], rDate[100], rIn[100], rOut[100], rFee[100], rCount = 0;
                                         /* rOut = -1 while vehicle is still parked */

int findVehicle(int no)                  /* search: index or -1 */
{
    int i;
    for (i = 0; i < vCount; i++)
        if (vNo[i] == no) return i;
    return -1;
}

int findActive(int no)                   /* search: record index or -1 */
{
    int i;
    for (i = 0; i < rCount; i++)
        if (rVeh[i] == no && rOut[i] == -1) return i;
    return -1;
}

void readTime(int *t)                    /* pointer returns minutes */
{
    int h, m;
    printf("Time (HH MM): ");
    scanf("%d %d", &h, &m);
    *t = h * 60 + m;
}

void registerVehicle()
{
    int no;
    printf("Vehicle number: ");
    scanf("%d", &no);
    if (findVehicle(no) != -1) { printf("Already registered.\n"); return; }
    vNo[vCount] = no;
    printf("Type (1=Bike 2=Car 3=Truck): ");
    scanf("%d", &vType[vCount]);
    vCount++;
}

void showSlots()
{
    int i;
    for (i = 0; i < 10; i++) {
        if (slot[i] == 0) printf("Slot %d: Available\n", i + 1);
        else printf("Slot %d: Occupied by %d\n", i + 1, slot[i]);
    }
}

void vehicleEntry()
{
    int no, s = 0;
    printf("Vehicle number: ");
    scanf("%d", &no);
    if (findVehicle(no) == -1 || findActive(no) != -1) { printf("Not registered or already parked.\n"); return; }
    while (s < 10 && slot[s] != 0) s++;
    if (s == 10) { printf("Parking full.\n"); return; }
    printf("Date (DDMMYYYY): ");
    scanf("%d", &rDate[rCount]);
    readTime(&rIn[rCount]);
    rVeh[rCount] = no;
    rSlot[rCount] = s;
    rOut[rCount] = -1;
    slot[s] = no;
    rCount++;
    printf("Slot %d assigned.\n", s + 1);
}

void vehicleExit()
{
    int no, r, mins, hours;
    printf("Vehicle number: ");
    scanf("%d", &no);
    r = findActive(no);
    if (r == -1) { printf("Vehicle is not parked.\n"); return; }
    readTime(&rOut[r]);
    mins = rOut[r] - rIn[r];
    if (mins < 0) mins += 1440;                  /* next day */
    hours = (mins + 59) / 60;                    /* round up */
    if (hours < 1) hours = 1;
    rFee[r] = hours * 10 * vType[findVehicle(no)];   /* Bike 10, Car 20, Truck 30 per hour */
    slot[rSlot[r]] = 0;
    printf("Duration: %d hr %d min, Fee: %d\n", mins / 60, mins % 60, rFee[r]);
}

void searchRecords()
{
    int choice, key, i;
    printf("Search by 1) Vehicle number 2) Date: ");
    scanf("%d", &choice);
    printf("Value: ");
    scanf("%d", &key);
    for (i = 0; i < rCount; i++) {
        if ((choice == 1 && rVeh[i] == key) || (choice == 2 && rDate[i] == key)) {
            printf("Vehicle %d, Slot %d, Date %d, In %d:%02d, ", rVeh[i], rSlot[i] + 1, rDate[i], rIn[i] / 60, rIn[i] % 60);
            if (rOut[i] == -1) printf("Still parked\n");
            else printf("Out %d:%02d, Fee %d\n", rOut[i] / 60, rOut[i] % 60, rFee[i]);
        }
    }
}

void dailySummary()
{
    int date, i, total = 0, exited = 0, money = 0;
    printf("Date (DDMMYYYY): ");
    scanf("%d", &date);
    for (i = 0; i < rCount; i++) {
        if (rDate[i] == date) {
            total++;
            if (rOut[i] != -1) { exited++; money += rFee[i]; }
        }
    }
    printf("Entered: %d, Exited: %d, Still parked: %d, Collection: %d\n", total, exited, total - exited, money);
}

int main()
{
    int choice = -1;
    while (choice != 0) {
        printf("\n1.Register 2.Slots 3.Entry 4.Exit 5.Search 6.Summary 0.Exit\nChoice: ");
        scanf("%d", &choice);
        if (choice == 1) registerVehicle();
        else if (choice == 2) showSlots();
        else if (choice == 3) vehicleEntry();
        else if (choice == 4) vehicleExit();
        else if (choice == 5) searchRecords();
        else if (choice == 6) dailySummary();
    }
    return 0;
}
