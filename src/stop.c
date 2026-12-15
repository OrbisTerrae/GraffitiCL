/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */

/* 
 * File:   stop.c
 * Author: Orbis Terrae <https://sites.google.com/site/oterrae/home>
 * 
 * Created on May 3, 2018, 1:41 PM
 */

#include <stdio.h>
#include <math.h>
#include "stop.h"
#include "tags.h"

#define STOP_MOVEMENT_THRESHOLD_METRES 0.0999
#define STOP_MIN_DURATION_SECONDS 8.0

int init_stops(file_stops_struct* file_stops, int index){
    for(int i  = 0 ; i < MAX_STOPS ; i++){
        file_stops->stop_duration[i] = 0;
        file_stops->stop_duration_index[i] = 0;
    }
    file_stops->index = index;
    file_stops->nb_stops = 0 ;
    return 0;
}

int release_stops(file_stops_struct* file_stops){
    return 0;
}
void print_stops(file_stops_struct* file_stops){
    if(file_stops->nb_stops > 0){
        printf ("STOP [%d]: %d stops\n", file_stops->index, file_stops->nb_stops);
        for (int i = 0; i < file_stops->nb_stops; i++) {
            printf("\t Start at sample [%d] for %ds\n", file_stops->stop_duration_index[i], file_stops->stop_duration[i]);
        }
        printf("\n");
    }
}

int calc_stops(file_stops_struct* file_stops, GPS_atom* gps, int samples){
    int stop_active = 0;
    int start_index = 0;
    double start_time = 0.0;
    file_stops->nb_stops = 0;

    if (gps == NULL || samples < 2) {
        return 0;
    }

    for (int i = 1; i < samples; i++) {
        if (gps[i].distFromPrev < STOP_MOVEMENT_THRESHOLD_METRES) {
            if (!stop_active) {
                stop_active = 1;
                start_index = i - 1;
                start_time = gps[i - 1].ms;
            }
        } else if (stop_active) {
            double duration = (double)gps[i - 1].ms - start_time;
            if (duration >= STOP_MIN_DURATION_SECONDS &&
                    file_stops->nb_stops < MAX_STOPS) {
                int stop = file_stops->nb_stops++;
                file_stops->stop_duration[stop] = (int)lround(duration);
                file_stops->stop_duration_index[stop] = start_index;
            }
            stop_active = 0;
        }
    }

    if (stop_active) {
        double duration = (double)gps[samples - 1].ms - start_time;
        if (duration >= STOP_MIN_DURATION_SECONDS &&
                file_stops->nb_stops < MAX_STOPS) {
            int stop = file_stops->nb_stops++;
            file_stops->stop_duration[stop] = (int)lround(duration);
            file_stops->stop_duration_index[stop] = start_index;
        }
    }

    return 0;
}
