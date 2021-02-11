#include "RecursionToTheRescue.h"
#include "map.h"
#include <climits>
#include <iostream>
#include "Disasters.h"
#include "queue.h"
#include "hashset.h"
#include "string.h"
#include "simpio.h"
using namespace std;

/* * * * Doctors Without Orders * * * */

/**
 * Given a list of doctors and a list of patients, determines whether all the patients can
 * be seen. If so, this function fills in the schedule outparameter with a map from doctors
 * to the set of patients that doctor would see.
 *
 * @param doctors  The list of the doctors available to work.
 * @param patients The list of the patients that need to be seen.
 * @param schedule An outparameter that will be filled in with the schedule, should one exist.
 * @return Whether or not a schedule was found.
 */

bool recursion (Vector<Doctor>& Do, Vector<Patient> Pa, Map<string, Set<string>>& schedule, Set<string>& check, int& zz, int& count, Set<int> same_number);

bool canAllPatientsBeSeen(const Vector<Doctor>& doctors,
                          const Vector<Patient>& patients,
                          Map<string, Set<string>>& schedule) {
    // put the numbers, doctors' hoursFree, in ascending order
    Vector<Doctor> Do;
    string a;
    int b;
    int c = 0;

    for (int i = 0; i < doctors.size(); ++i) {
        Do.add(doctors[i]);
    }

    do {
        c = 0;

        for (int i = 0; i < Do.size()-1; ++i) {
            if (Do[i].hoursFree > Do[i + 1].hoursFree) {
                a = Do[i].name;
                b = Do[i].hoursFree;

                Do[i].name = Do[i+1].name;
                Do[i].hoursFree = Do[i+1].hoursFree;

                Do[i + 1].name = a;
                Do[i + 1].hoursFree = b;

                c += 1;
            }
        }

    } while(c > 0);

    /*
    for (int i = 0; i <Do.size(); ++i) {
        cout << Do[i].hoursFree << endl;
    }
    */

    // put the numbers, patients' hoursNeeded, in ascending order
    Vector<Patient> Pa;
    a = "";
    b = 0;
    c = 0;


    for (int i = 0; i < patients.size(); ++i) {
        Pa.add(patients[i]);
    }


    do {
        c = 0;

        for (int i = 0; i < Pa.size()-1; ++i) {
            if (Pa[i].hoursNeeded > Pa[i + 1].hoursNeeded) {
                a = Pa[i].name;
                b = Pa[i].hoursNeeded;

                Pa[i].name = Pa[i+1].name;
                Pa[i].hoursNeeded = Pa[i+1].hoursNeeded;

                Pa[i + 1].name = a;
                Pa[i + 1].hoursNeeded = b;

                c += 1;
            }
        }

    } while(c > 0);

    /*
    for (int i = 0; i <Pa.size(); ++i) {
        cout << Pa[i].hoursNeeded << endl;
    }
    */

    int zz = 0;
    int count = 0;
    Set<string> check;

    // if patient has a same hoursNeeded, just skip it. This will elevate recursion's efficiency.
    Set<int> same_number;

    for (int i = 0; i <Pa.size(); ++i) {
        check.add(Pa[i].name);
    }

    cout << "total: " << count << endl;
    bool answer = recursion (Do, Pa, schedule, check, zz, count, same_number);
    cout << "total: " << count << endl;


    return answer;
}

bool recursion (Vector<Doctor>& Do, Vector<Patient> Pa, Map<string, Set<string>>& schedule, Set<string>& check, int& zz, int& count, Set<int> same_number) {
    count += 1;
    same_number.clear();

    if (check.size() == 0) {
        zz = 1;
        return true;
    }

    for (int k = Pa.size()-1; k > -1; --k) {
        for (int i = Do.size()-1; i > -1; --i) {

            if (check.contains(Pa[k].name) && Do[i].hoursFree > 0 && !same_number.contains(Pa[k].hoursNeeded)) {
                if (Pa[k].hoursNeeded <= Do[i].hoursFree) {
                    schedule[Do[i].name].add(Pa[k].name);
                    Do[i].hoursFree -= Pa[k].hoursNeeded;
                    check.remove(Pa[k].name);
                    same_number.add(Pa[k].hoursNeeded);

                    recursion (Do, Pa, schedule, check, zz, count, same_number);

                    if (zz == 1) {
                        return true;
                    }

                    Do[i].hoursFree += Pa[k].hoursNeeded;
                    check.add(Pa[k].name);
                    schedule[Do[i].name].remove(Pa[k].name);

                }

            }
        }
    }

    return false;

}

/* * * * Disaster Planning * * * */

/**
 * Given a transportation grid for a country or region, along with the number of cities where disaster
 * supplies can be stockpiled, returns whether it's possible to stockpile disaster supplies in at most
 * the specified number of cities such that each city either has supplies or is connected to a city that
 * does.
 * <p>
 * This function can assume that every city is a key in the transportation map and that roads are
 * bidirectional: if there's a road from City A to City B, then there's a road from City B back to
 * City A as well.
 *
 * @param roadNetwork The underlying transportation network.
 * @param numCities   How many cities you can afford to put supplies in.
 * @param locations   An outparameter filled in with which cities to choose if a solution exists.
 * @return Whether a solution exists.
 */
// find a city not stockpiled and the number of cities not covered near it is the most.
void che(string& cmp, const Map<string, Set<string>>& roadNetwork, Set<string>& check, Set<string>& check2, int& a_two) {
    int a_one = 0;
    //int a_two = 0;

    for (string key: roadNetwork) {
        if (!check2.contains(key)) {
                if (cmp == "") {
                    cmp = key;
                }

                a_one = 0;

                if (check.contains(key)) {
                    a_one += 1;
                }

                for (string k: check) {
                    if (roadNetwork[key].contains(k)) {
                        a_one += 1;
                    }
                }


                if (a_one > a_two) {
                    cmp = key;
                    a_two = a_one;
                }

        }
    }

    return;
}

// After a city is stockpiled, cities will be covered. Checking if there is a city not stockpiled and only a city not covered near it.
int check_zz(const Map<string, Set<string>>& roadNetwork, Set<string>& check, int zz) {
    for (string key: check) {
        int num = 0;
        for (string key2: roadNetwork[key]) {
            if (check.contains(key2)) {
                num += 1;
            }
        }

        if (num == 1) {
            zz = 1;
            return zz;
        }
    }

    return 0;
}

void check_zz2(const Map<string, Set<string>>& roadNetwork, Set<string>& check, string& cmp) {
    for (string key: check) {
        int num = 0;
        for (string key2: roadNetwork[key]) {
            if (check.contains(key2)) {
                num += 1;
            }
        }

        if (num == 1) {
            for (string key2: roadNetwork[key]) {
                if (check.contains(key2)) {
                    cmp = key2;
                }
            }
            return;
        }
    }
    return;
}

// check if there is any city locates in the corner. I mean if there is a only city beside the city.
int check_bb(const Map<string, Set<string>>& roadNetwork, Set<string>& check, int bb) {
    for (string key: check) {
        if (roadNetwork[key].size() == 1) {
            bb = 1;
            return bb;
        }
    }

    return 0;
}

void check_bb2(const Map<string, Set<string>>& roadNetwork, Set<string>& check, string& cmp) {
    for (string key: check) {
        if (roadNetwork[key].size() == 1) {
            for (string key2: roadNetwork[key]) {
                cmp = key2;
            }
            return;
        }
    }

    return;
}

bool recursion2(const Map<string, Set<string>>& roadNetwork, Set<string>& locations, Set<string>& check, Set<string>& check2, int& final, int& gg, Vector<Set<string>>& track, Vector<int>& tra, int& aei) {

    int bb = 0;
    bb = check_bb(roadNetwork, check, bb);

    int zz = 0;
    zz = check_zz(roadNetwork, check, zz);

    // address this first. There must be a stockpiled city beside a corner.
    if (bb == 1) {
        // the city is stockpiled
        string cmp;

        // nearly same with check_bb
        check_bb2(roadNetwork, check, cmp);

        // record which cities are covered
        Set<string> re;
        if (check.contains(cmp)) {
            // remove cities are stockpiled
            check.remove(cmp);
            re.add(cmp);
        }
        // record which cities are stockpiled
        check2.add(cmp);
        for (string key: roadNetwork[cmp]) {
            if (check.contains(key)) {
                // remove cities are covered
                check.remove(key);
                // record cities are covered
                re.add(key);
            }
        }
        // if all the cities are covered
        if (check.size() == 0) {
            Set<string> tmp;
            if(final == 0) {                
                for (string key: check2) {
                    locations.add(key);
                    tmp.add(key);
                }
                track.add(tmp);
                final = locations.size();
            } else {
                tra.add(check2.size());
                if (check2.size() < final) {
                    locations.clear();                                       
                    for (string key: check2) {
                        locations.add(key);
                        tmp.add(key);
                    }
                    track.add(tmp);
                    final = locations.size();
                    gg += 1;
                }
            }

        }   else {
            recursion2(roadNetwork, locations, check, check2, final, gg, track, tra, aei);
        }
        //recover your record
        check2.remove(cmp);
        for (string key: re) {
            check.add(key);

        }
        re.clear();


        if (gg == 1) {

            return true;
        }


    } else {
       // After a city is stockpiled, cities will be covered. Checking if there is a city not stockpiled and only a city not covered near it.
       if (zz == 1) {
        string cmp;

        check_zz2(roadNetwork, check, cmp);

        Set<string> re;
        if (check.contains(cmp)) {
            check.remove(cmp);
            re.add(cmp);
        }
        check2.add(cmp);
        for (string key: roadNetwork[cmp]) {
            if (check.contains(key)) {
                check.remove(key);
                re.add(key);
            }
        }
        if (check.size() == 0) {
            Set<string> tmp;
            if(final == 0) {
                for (string key: check2) {
                    locations.add(key);
                    tmp.add(key);
                }
                track.add(tmp);
                final = locations.size();
            } else {
                tra.add(check2.size());
                if (check2.size() < final) {
                    locations.clear();
                    for (string key: check2) {
                        locations.add(key);
                        tmp.add(key);
                    }
                    track.add(tmp);
                    final = locations.size();
                    gg += 1;
                }
            }

        }   else {
            recursion2(roadNetwork, locations, check, check2, final, gg, track, tra, aei);
        }

        check2.remove(cmp);
        for (string key: re) {
            check.add(key);           
        }
        re.clear();

      }
        string cmp;
        Set<string> re;

////////////////////

    cmp = "";
    int a_two = 0;

    // find a city not stockpiled and the number of cities not covered near it is the most.
    che(cmp, roadNetwork, check, check2, a_two);
    int a_twotwo = a_two;

    if (check.contains(cmp)) {
        check.remove(cmp);
        re.add(cmp);
    }
    check2.add(cmp);
    for (string key: roadNetwork[cmp]) {
        if (check.contains(key)) {
            check.remove(key);
            re.add(key);
        }
    }
    if (check.size() == 0) {
        Set<string> tmp;
        if(final == 0) {
            for (string key: check2) {
                locations.add(key);
                tmp.add(key);
            }
            track.add(tmp);
            final = locations.size();
        } else {
            tra.add(check2.size());
            if (check2.size() < final) {
                locations.clear();
                for (string key: check2) {
                    locations.add(key);
                    tmp.add(key);
                }
                track.add(tmp);
                final = locations.size();
                gg += 1;
            }
        }

    }   else {
        recursion2(roadNetwork, locations, check, check2, final, gg, track, tra, aei);
    }

    if (gg == 1) {

        return true;
    }

    string cmp2 = cmp;

    ////////////

    check2.remove(cmp);
    for (string key: re) {
        check.add(key);     
    }
    re.clear();

    // if another city has the same most number of cities not covered near it
    for (string key: roadNetwork) {
        if (!check2.contains(key) && key != cmp2) {
                cmp = "";

                int a_one = 0;

                if (check.contains(key)) {
                    a_one += 1;
                }

                for (string k: check) {
                    if (roadNetwork[key].contains(k)) {
                        a_one += 1;
                    }
                }

                // here
                if (a_one == a_twotwo) {
                    cmp = key;
                    if (check.contains(cmp)) {
                        check.remove(cmp);
                        re.add(cmp);
                    }
                    check2.add(cmp);
                    for (string key2: roadNetwork[cmp]) {
                        if (check.contains(key2)) {
                            check.remove(key2);
                            re.add(key2);
                        }
                    }
                    if (check.size() == 0) {
                        Set<string> tmp;
                        if(final == 0) {
                            for (string key2: check2) {
                                locations.add(key2);
                                tmp.add(key);
                            }
                            track.add(tmp);
                            final = locations.size();
                        } else {
                            tra.add(check2.size());
                            if (check2.size() < final) {
                                locations.clear();
                                for (string key2: check2) {
                                    locations.add(key2);
                                    tmp.add(key);
                                }
                                track.add(tmp);
                                final = locations.size();
                                gg += 1;
                            }
                        }

                    }   else {
                        recursion2(roadNetwork, locations, check, check2, final, gg, track, tra, aei);
                    }

                    if (gg == 1) {
                        return true;
                    }

                    check2.remove(cmp);
                    for (string key2: re) {
                        check.add(key2);                        
                    }
                    re.clear();

                }

        }
    }


}

    return true;
}


bool canBeMadeDisasterReady(const Map<string, Set<string>>& roadNetwork, int numCities, Set<string>& locations) {
    // [TODO: Delete these lines and implement this function!]
    //(void)(roadNetwork, numCities, locations);
    Set<string> check;
    Set<string> check2;
    Set<string> standard;
    Vector<Set<string>> track;

    for (string key: roadNetwork) {
        check.add(key);
    }
    bool answer = false;

    int final = 0;
    int gg = 0;
    Vector<int> tra;
    int aei = 0;

    recursion2(roadNetwork, locations, check, check2, final, gg, track, tra, aei);

    if (numCities >= final) {
        answer = true;
    }

    return answer;
}




/* * * * Winning the Election * * * */

/**
 * Given a list of the states in the election, including their popular and electoral vote
 * totals, and the number of electoral votes needed, as well as the index of the lowest-indexed
 * state to consider, returns information about how few popular votes you'd need in order to
 * win that at least that many electoral votes.
 *
 * @param electoralVotesNeeded the minimum number of electoral votes needed
 * @param states All the states in the election (plus DC, if appropriate)
 * @param minStateIndex the lowest index in the states Vector that should be considered
 */

MinInfo minPopularVoteToGetAtLeast(int electoralVotesNeeded, const Vector<State>& states, int minStateIndex) {
    // [TODO: Delete these lines and implement this function!]
    (void)(electoralVotesNeeded);
    (void)(states);
    (void)(minStateIndex);



    MinInfo apple;
    return apple;
}

/**
 * Given a list of all the states in an election, including their popular and electoral vote
 * totals, returns information about how few popular votes you'd need to win in order to win
 * the presidency.
 *
 * @param states All the states in the election (plus DC, if appropriate)
 * @return Information about how few votes you'd need to win the election.
 */



int min_number (Vector<State> state2, HashSet<int>& already_used, int& min, int half_total, int& current_totalp, int& current_totale, int& min_e, HashSet<int>& sta, Set<int> aaaa, int kk, HashSet<HashSet<int>>& memory, int& count, Vector<int>& already, HashMap<int, HashSet<HashSet<int>>>& memory2) {


    //if (count == 20000 || count == 50000 || count == 100000) {
        //cout << count << endl;
    //}

    //cout << min << endl;

    count += 1;
    //cout << "count: " << count << endl;

    if (min != 0 && current_totale >= half_total) {
        return 0;
    }

    if (min != 0 && current_totalp >= min) {
        return 0;
    }

    /*
    Set<int> checkk;
    int che = 0;
    for (int i: aaaa) {
        checkk.add(i);
    }
    for (int i: already_used) {
        checkk.add(i);
    }
    for (int i = 0; i < state2.size(); ++i) {
        if (checkk.contains(i)) {
            che += 1;
        }
    }
    if (che == state2.size()) {
        return 0;
    }
    */

    HashSet<int> tmp;


    if (kk == 0) {
        kk = 1;
        for (int i = 0; i < state2.size(); ++i) {
            //if (!aaaa.contains(i)) {
                aaaa.add(i);
                if (!already_used.contains(i)) {


                    current_totalp += state2[i].popularVotes/2 + 1;
                    current_totale += state2[i].electoralVotes;
                    already_used.add(i);
                    already.add(i);

                    if (min == 0 && current_totale >= half_total) {
                        min = current_totalp;
                        min_e = current_totale;
                        sta.clear();
                        sta += already_used;
                    }
                    else if (min != 0 && current_totalp < min && current_totale >= half_total) {
                        min = current_totalp;
                        min_e = current_totale;
                        sta.clear();
                        sta += already_used;
                    }
                    min_number(state2, already_used, min, half_total, current_totalp, current_totale, min_e, sta, aaaa, kk, memory, count, already, memory2);

                    //return min;

                    //cout << "memory size: " << memory.size() << endl;
                    memory.clear();

                    already_used.remove(i);
                    already.remove(already.size()-1);
                    current_totalp -= state2[i].popularVotes/2 + 1;
                    current_totale -= state2[i].electoralVotes;
                }

        }
    }

    if (kk == 1) {
        for (int i = 0; i < state2.size(); ++i) {
            if (!aaaa.contains(i)) {
                if (!already_used.contains(i)) {
                    tmp.clear();
                    tmp += already_used;
                    tmp.add(i);
                    /*
                    if (memory.contains(tmp)) {
                        //////////count += 1;
                    }
                    */



                    /*
                    int abc = 0;
                    for (HashSet<int> key: memory2) {
                        int cou = 0;
                        if (key.size() <= tmp.size()) {
                            for (int key2: key) {
                                    if (tmp.contains(key2)) {
                                        cou += 1;
                                    }

                                    if (cou == key.size()) {
                                        abc = 1;
                                        break;
                                    }
                            }
                        }

                        if (abc == 1) {
                            break;
                        }
                    }
                    */


                    if (!memory2[tmp.size()].contains(tmp)) {

                        //count += 1;
                        //cout << count << endl;

                        memory2[tmp.size()].add(tmp);

                        //cout << "memory size: " << memory.size() << endl;

                        current_totalp += state2[i].popularVotes/2 + 1;
                        current_totale += state2[i].electoralVotes;
                        already_used.add(i);
                        already.add(i);

                        if (current_totalp == 8221109) {
                            for (int key: already_used) {
                                 cout << "name: " << state2[key].name;
                                 cout << " popularvotes: " << state2[key].popularVotes;
                                 cout <<  endl;
                            }
                            getLine("STOPSTOP");
                        }

                        /*
                        if (current_totale >= half_total) {
                            memory2.add(already_used);
                            cout << "star: ";
                            for (int p = 0; p < already.size(); ++p) {
                                cout << already[p] << " ";
                            }
                            cout << endl;
                        } else {
                            for (int p = 0; p < already.size(); ++p) {
                                cout << already[p] << " ";
                            }
                            cout << endl;
                        }
                        */


                        if (min == 0 && current_totale >= half_total) {
                            min = current_totalp;
                            min_e = current_totale;
                            sta.clear();
                            sta += already_used;

                            /*
                            cout << "Real star star: ";
                            for (int p = 0; p < already.size(); ++p) {
                                cout << already[p] << " ";
                            }
                            cout << endl;
                            */


                        }
                        else if (min != 0 && current_totalp < min && current_totale >= half_total) {
                            min = current_totalp;
                            min_e = current_totale;
                            sta.clear();
                            sta += already_used;

                            /*
                            cout << "Real star star: ";
                            for (int p = 0; p < already.size(); ++p) {
                                cout << already[p] << " ";
                            }
                            cout << endl;
                            */

                        }

                        if (min == 0) {
                            min_number(state2, already_used, min, half_total, current_totalp, current_totale, min_e, sta, aaaa, kk, memory, count, already, memory2);
                        }
                        else if (min != 0 && current_totalp < min) {
                            min_number(state2, already_used, min, half_total, current_totalp, current_totale, min_e, sta, aaaa, kk, memory, count,  already, memory2);
                        }

                        already_used.remove(i);
                        already.remove(already.size()-1);

                        //cout << "minus: " << i << endl;
                        current_totalp -= state2[i].popularVotes/2 + 1;
                        current_totale -= state2[i].electoralVotes;

                    }
                }
            }
        }
    }

    return min;
}

void abc(Vector<State> states, Vector<State> state5,int current_totalp, int current_totale, int half_total, int& min, int& count, int& min_e, HashSet<int> already_used, HashSet<int>& sta) {
    count += 1;

    if (current_totale >= half_total) {
        if (min == 0) {
            min = current_totalp;
            min_e = current_totale;
            sta.clear();
            sta += already_used;
            return;
        }

        if (min != 0) {
            if (current_totalp < min) {
                min = current_totalp;
                min_e = current_totale;
                sta.clear();
                sta += already_used;
                return;
            }
        }

        return;
    }

    if (min != 0) {
        if (current_totalp >= min) {
            return;
        }
    }


    if (states.isEmpty()) {
        return;
    }

    State choose = states[0];
    int a = 0;
    for (int i = 0; i < state5.size(); ++i) {
        if (state5[i].name == choose.name) {
            a = i;
            break;
        }
    }
    states.remove(0);

    if (count % 2 == 0) {
        already_used.add(a);
        abc(states, state5, current_totalp+choose.popularVotes/2 +1, current_totale+choose.electoralVotes, half_total, min, count, min_e, already_used, sta);

        already_used.remove(a);
        abc(states, state5, current_totalp, current_totale, half_total, min, count, min_e, already_used, sta);
    }
    else {
        abc(states, state5, current_totalp, current_totale, half_total, min, count, min_e, already_used, sta);

        already_used.add(a);
        abc(states, state5, current_totalp+choose.popularVotes/2 +1, current_totale+choose.electoralVotes, half_total, min, count, min_e, already_used, sta);
    }



    return;
}


MinInfo minPopularVoteToWin(const Vector<State>& states) {

    int total = 0;
        int half_total = 0;
        for (int i = 0; i < states.size(); ++i) {
            total += states[i].electoralVotes;
        }

        half_total = total/2 + 1;

        HashSet<int> already_used;
        int min = 0;

        int current_totalp = 0;
        int current_totale = 0;
        int min_e = 0;
        HashSet<int> sta;
        Set<int> aaaa;
        int kk = 0;

        Vector<State> state3;
        Vector<State> state4;
        Vector<float> state44;
        state3 += states;
        state4 += states;
        Vector<State> state2;
        Vector<State> state5;


        for (int i = 0; i < states.size(); ++i) {
            state44.add((float)states[i].electoralVotes/(float)states[i].popularVotes);
        }

        //Vector<State> state2;
        /*
        Set<int> che;

        do {
            float cmp = 0;
            int idx = 0;
            for (int i = 0; i < state44.size(); ++i) {
                if (!che.contains(i)) {
                    if (cmp == 0) {
                        cmp = state44[i];
                        idx = i;
                    }

                    if (state44[i] > cmp) {
                        cmp = state44[i];
                        idx = i;
                    }

                    //if (i == state44.size() - 1) {
                      //  state2.add(states[idx]);
                        //che.add(idx);
                    //}

                }
            }
            state2.add(states[idx]);
            che.add(idx);

        } while (che.size() != state44.size());
        */

        /*
        do
        {
        State cmp;
        cmp.name = "";
        cmp.popularVotes = 0;
        cmp.electoralVotes = 0;

        int ind = 0;
        for (int i = 0; i < state3.size(); ++i) {
            if (cmp.electoralVotes == 0) {
                cmp = state3[i];
                ind = i;
            }

            if (state3[i].electoralVotes > cmp.electoralVotes) {
                cmp = state3[i];
                ind = i;
            }

            if (i == state3.size() - 1) {
                state2.add(cmp);
                state3.remove(ind);
            }
        }
        } while (state3.size() != 0);


        HashSet<HashSet<int>> memory;
        HashMap<int, HashSet<HashSet<int>>> memory2;

        int count = 0;
        Vector<int> already;

        MinInfo apple;

        apple.popularVotesNeeded = min_number(state2, already_used, min, half_total, current_totalp, current_totale, min_e, sta, aaaa, kk, memory, count, already, memory2);

        cout << "count: " << count << endl;

        cout << "answer: ";

        for (int key: sta) {
            cout << key << " ";

            for (int i = 0; i < states.size(); ++i) {
                if (state2[key].name == states[i].name) {
                    apple.statesUsed.add(states[i]);
                }
            }

        }

        cout << endl;
        */



        int count = 0;
        MinInfo apple;

        state5 += states;


        abc(states, state5, current_totalp, current_totale, half_total, min, count, min_e, already_used, sta);
        cout << "cccount: " << count << endl;


        for (int key: sta) {
            apple.statesUsed.add(states[key]);
        }



        apple.popularVotesNeeded = min;


        //1153

    return apple;
}
