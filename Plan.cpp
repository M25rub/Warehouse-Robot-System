#include "Plan.h"

void deleteLegs(Leg* leg) {
    while (leg != NULL) {
        Leg* after = leg->next;
        delete[] leg->path;
        delete leg;
        leg = after; } }

// frees every trip, stop and leg of a plan
void deletePlan(Plan* plan) {
    if (plan == NULL) {
        return; }
    Trip* trip = plan->trips;
    while (trip != NULL) {
        Trip* afterTrip = trip->next;
        PlanStop* stop = trip->stops;
        while (stop != NULL) {
            PlanStop* afterStop = stop->next;
            delete stop;
            stop = afterStop; }
        deleteLegs(trip->legs);
        delete trip;
        trip = afterTrip; }
    delete plan; }
