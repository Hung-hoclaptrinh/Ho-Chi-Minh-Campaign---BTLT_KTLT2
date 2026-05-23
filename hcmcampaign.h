#ifndef _H_HCM_CAMPAIGN_H_
#define _H_HCM_CAMPAIGN_H_

#include "main.h"

class Unit;
class UnitList;
class Army;
class TerrainElement;

class Vehicle;
class Infantry;

class LiberationArmy;
class ARVN;

class Position;

class Road;
class Mountain;
class River;
class Urban;
class Fortification;
class SpecialZone;

class BattleField;

class HCMCampaign;
class Configuration;

enum VehicleType {
    TRUCK, MORTAR, ANTIAIRCRAFT, ARMOREDCAR, APC, ARTILLERY, TANK
};

enum InfantryType {
    SNIPER, ANTIAIRCRAFTSQUAD, MORTARSQUAD, ENGINEER, SPECIALFORCES, REGULARINFANTRY
};

class Position {
private:
    int r, c;
public:
    Position(int r = 0, int c = 0);
    Position(const string &str_pos);
    int getRow() const;
    int getCol() const;
    void setRow(int r);
    void setCol(int c);
    string str() const;
};

class Unit {
protected:
    int quantity, weight;
    Position pos;
public:
    Unit(int quantity, int weight, Position pos);
    virtual ~Unit();
    virtual int getAttackScore() = 0;
    Position getCurrentPosition() const;
    virtual string str() const = 0;
    int getQuantity() const;
    void setQuantity(int q);
    int getWeight() const;
    void setWeight(int w);
};

class Vehicle : public Unit {
private:
    VehicleType vehicleType;
public:
    Vehicle(int quantity, int weight, const Position pos, VehicleType vehicleType);
    int getAttackScore() override;
    string str() const override;
    VehicleType getVehicleType() const { return vehicleType; }
};

class Infantry : public Unit {
private:
    InfantryType infantryType;
public:
bool Isperfectsquare(int n);
    int Personalscore(int score);
    Infantry(int quantity, int weight, const Position pos, InfantryType infantryType);
    int getAttackScore() override;
    string str() const override;
    InfantryType getInfantryType() const { return infantryType; }
};

class UnitList {
private:
    vector<Unit*> units;
    int capacity;
public:
    UnitList(int capacity);
    ~UnitList();
    bool insert(Unit* unit);
    bool isContain(VehicleType vehicleType);
    bool isContain(InfantryType infantryType);
    string str() const;
    const vector<Unit*>& getUnits() const;
};

class TerrainElement {
public:
    TerrainElement();
    virtual ~TerrainElement();
    virtual void getEffect(Army* army, const Position& terrainPos) = 0;
};

class Road : public TerrainElement {
public:
    void getEffect(Army* army, const Position& terrainPos) override;
};

class Mountain : public TerrainElement {
public:
    void getEffect(Army* army, const Position& terrainPos) override;
};

class River : public TerrainElement {
public:
    void getEffect(Army* army, const Position& terrainPos) override;
};

class Urban : public TerrainElement {
public:
    void getEffect(Army* army, const Position& terrainPos) override;
};

class Fortification : public TerrainElement {
public:
    void getEffect(Army* army, const Position& terrainPos) override;
};

class SpecialZone : public TerrainElement {
public:
    void getEffect(Army* army, const Position& terrainPos) override;
};

class BattleField {
private:
    int n_rows, n_cols;
    vector<pair<Position*, TerrainElement*>> terrain;
public:
    BattleField(int n_rows, int n_cols, vector<Position*> arrayForest,
                vector<Position*> arrayRiver, vector<Position*> arrayFortification,
                vector<Position*> arrayUrban, vector<Position*> arraySpecialZone,
                vector<Position*> arrayRoad);
    ~BattleField();
    const vector<pair<Position*, TerrainElement*>>& getTerrain() const { return terrain; }
    string str() const;
};

class Army {
protected:
    int LF, EXP;
    string name;
    UnitList* unitList;
    BattleField* battleField;
public:
    Army(Unit** unitArray, int size, string name, BattleField* battleField);
    virtual void fight(Army* enemy, bool defense = false) = 0;
    virtual string str() const = 0;
    virtual ~Army();
    int getLF() const;
    int getEXP() const;
    vector<Unit*> getUnits() const { 
        return unitList ? unitList->getUnits() : vector<Unit*>();
    }
    void setLF(int lf) { LF = min(max(lf, 0), 1000); }
    void setEXP(int exp) { EXP = min(max(exp, 0), 500); }
    void setUnitList(UnitList* newList) { 
        delete unitList;
        unitList = newList;
    }
};

class LiberationArmy : public Army {
private:
    vector<Unit*> unitListCopy;
    bool isSpecialNumber(int S, int k);
    vector<Unit*> findMinCombination(vector<Unit*> units, int target);
    void updateIndices();
    int nearestFibonacci(int n);
    void confiscateEnemyUnits(Army* enemy);
    void removeUnits(const vector<Unit*>& unitsToRemove);
public:
    LiberationArmy(const Unit** unitArray, int size, string name, BattleField* battleField);
    LiberationArmy(Unit** unitArray, int size, string name, int dummy); 
    void fight(Army* enemy, bool defense = false) override;
    string str() const override;
    ~LiberationArmy();
    void update() { updateIndices(); }
    vector<Unit*>& getUnitListCopy() { return unitListCopy; } // Getter cho unitListCopy
};

class ARVN : public Army {
private:
    vector<Unit*> unitListCopy;
    void updateIndices();
public:
    ARVN(const Unit** unitArray, int size, string name, BattleField* battleField);
    ARVN(Unit** unitArray, int size, string name, int dummy); 
    void fight(Army* enemy, bool defense = false) override;
    string str() const override;
    ~ARVN();
    void update() { updateIndices(); }
    vector<Unit*>& getUnitListCopy() { return unitListCopy; } // Getter cho unitListCopy
};

class Configuration {
public:
    int eventCode;
    int numRows;
    int numCols;
    vector<Position*> arrayForest;
    vector<Position*> arrayRiver;
    vector<Position*> arrayFortification;
    vector<Position*> arrayUrban;
    vector<Position*> arraySpecialZone;
    vector<Position*> arrayRoad;
    vector<Unit*> unitList;
    Configuration(const string& config_file_path);
    ~Configuration();
    string str() const;
    const vector<Unit*>& getLiberationUnits() const { return liberationUnits; }
    const vector<Unit*>& getARVNUnits() const { return ARVNUnits; }
private:
    void parsePositionArray(const string& str, vector<Position*>& positions);
    void parseUnitArray(const string& str, vector<Unit*>& units);
    vector<Unit*> liberationUnits;
    vector<Unit*> ARVNUnits;
};

class HCMCampaign {
private:
    Configuration* config;
    BattleField* battleField;
    LiberationArmy* liberationArmy;
    ARVN* arvn;
    vector<Position*> positions; 
    vector<Unit*> units; 
public:
    HCMCampaign(const string& config_file_path);
    ~HCMCampaign();
    void run();
    string printResult();
};

#endif