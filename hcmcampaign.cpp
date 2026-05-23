#include "hcmcampaign.h"


////////////////////////////////////////////////////////////////////////
/// STUDENT'S ANSWER BEGINS HERE
////////////////////////////////////////////////////////////////////////

// Position
Position::Position(int r, int c) : r(r), c(c) {}
Position::Position(const string &str_pos) {
    if (str_pos.empty() || str_pos[0] != '(' || str_pos.back() != ')') {
        r = c = 0;
        return;
    }
    size_t comma = str_pos.find(',');
    if (comma == string::npos || comma == 1 || comma == str_pos.size() - 2) {
        r = c = 0;
        return;
    }
    try {
        r = stoi(str_pos.substr(1, comma - 1));
        c = stoi(str_pos.substr(comma + 1, str_pos.size() - comma - 1));
    } catch (...) {
        r = c = 0;
    }
}
int Position::getRow() const { return r; }
int Position::getCol() const { return c; }
void Position::setRow(int r) { this->r = r; }
void Position::setCol(int c) { this->c = c; }
string Position::str() const { return "(" + to_string(r) + "," + to_string(c) + ")"; }

// Unit
Unit::Unit(int quantity, int weight, Position pos) : quantity(quantity), weight(weight), pos(pos) {}
Unit::~Unit() {}
Position Unit::getCurrentPosition() const { return pos; }
int Unit::getQuantity() const { return quantity; }
void Unit::setQuantity(int q) { quantity = q; }
int Unit::getWeight() const { return weight; }
void Unit::setWeight(int w) { weight = w; }

// Vehicle
Vehicle::Vehicle(int quantity, int weight, const Position pos, VehicleType vehicleType)
    : Unit(quantity, weight, pos), vehicleType(vehicleType) {}
    int Vehicle::getAttackScore() {
        int typeValue = static_cast<int>(vehicleType);
        return ceil((typeValue * 304 + quantity * weight) / 30.0);
    }
string Vehicle::str() const {
    string typeStr;
    switch (vehicleType) {
        case TRUCK: typeStr = "TRUCK"; break;
        case MORTAR: typeStr = "MORTAR"; break;
        case ANTIAIRCRAFT: typeStr = "ANTIAIRCRAFT"; break;
        case ARMOREDCAR: typeStr = "ARMOREDCAR"; break;
        case APC: typeStr = "APC"; break;
        case ARTILLERY: typeStr = "ARTILLERY"; break;
        case TANK: typeStr = "TANK"; break;
    }
    return "Vehicle[vehicleType=" + typeStr + ",quantity=" + to_string(quantity) +
           ",weight=" + to_string(weight) + ",position=" + pos.str() + "]";
}

// Infantry
bool Infantry::Isperfectsquare(int n) {
    if (n < 0) return false;
    int connect = static_cast<int>(sqrt(static_cast<double>(n)));
    return connect * connect == n;
}
int Infantry::Personalscore(int score) {
    int sum = score + 1 + 9 + 7 + 5;
    while (sum > 9) {
        int temp = sum;
        sum = 0;
        while (temp > 0) {
            sum += temp % 10;
            temp /= 10;
        }
    }
    return sum;
}
Infantry::Infantry(int quantity, int weight, const Position pos, InfantryType infantryType)
    : Unit(quantity, weight, pos), infantryType(infantryType) {}
int Infantry::getAttackScore() {
    int typeValue = static_cast<int>(infantryType);
    int score = typeValue * 56 + quantity * weight;
    if (typeValue == 4 && Isperfectsquare(weight))
        score += 75;
    int personalnumber = Personalscore(score);
    if (personalnumber > 7)
        quantity = static_cast<int>(ceil(1.2 * quantity));
    if (personalnumber < 3)
        quantity = static_cast<int>(ceil(0.9 * quantity));
    score = typeValue * 56 + quantity * weight;
    if (typeValue == 4 && Isperfectsquare(weight))
        score += 75;
    return score;
}
string Infantry::str() const {
    string typeStr;
    switch (infantryType) {
        case SNIPER: typeStr = "SNIPER"; break;
        case ANTIAIRCRAFTSQUAD: typeStr = "ANTIAIRCRAFTSQUAD"; break;
        case MORTARSQUAD: typeStr = "MORTARSQUAD"; break;
        case ENGINEER: typeStr = "ENGINEER"; break;
        case SPECIALFORCES: typeStr = "SPECIALFORCES"; break;
        case REGULARINFANTRY: typeStr = "REGULARINFANTRY"; break;
    }
    return "Infantry[infantryType=" + typeStr + ",quantity=" + to_string(quantity) +
           ",weight=" + to_string(weight) + ",position=" + pos.str() + "]";
}

// UnitList
UnitList::UnitList(int capacity) : capacity(capacity) {}

UnitList::~UnitList() {
    units.clear();
}

bool UnitList::insert(Unit* unit) {
    if (!unit || units.size() >= static_cast<size_t>(capacity)) return false;

    if (units.size() == static_cast<size_t>(capacity) - 1) {
        for (Unit* existing : units) {
            if (Vehicle* v1 = dynamic_cast<Vehicle*>(unit)) {
                if (Vehicle* v2 = dynamic_cast<Vehicle*>(existing)) {
                    if (v1->getVehicleType() == v2->getVehicleType()) {
                        existing->setQuantity(existing->getQuantity() + unit->getQuantity());
                        return true;
                    }
                }
            } else if (Infantry* i1 = dynamic_cast<Infantry*>(unit)) {
                if (Infantry* i2 = dynamic_cast<Infantry*>(existing)) {
                    if (i1->getInfantryType() == i2->getInfantryType()) {
                        existing->setQuantity(existing->getQuantity() + unit->getQuantity());
                        return true;
                    }
                }
            }
        }
    }

    if (dynamic_cast<Infantry*>(unit)) {
        units.insert(units.begin(), unit);
    } else {
        units.push_back(unit);
    }
    return true;
}

bool UnitList::isContain(VehicleType vehicleType) {
    for (Unit* unit : units) {
        Vehicle* vehicle = dynamic_cast<Vehicle*>(unit);
        if (vehicle && vehicle->getAttackScore() > 0 && vehicleType == vehicle->getVehicleType()) {
            return true;
        }
    }
    return false;
}

bool UnitList::isContain(InfantryType infantryType) {
    for (Unit* unit : units) {
        Infantry* infantry = dynamic_cast<Infantry*>(unit);
        if (infantry && infantry->getAttackScore() > 0 && infantryType == infantry->getInfantryType()) {
            return true;
        }
    }
    return false;
}

string UnitList::str() const {
    int count_vehicle = 0;
    int count_infantry = 0;
    string unit_list;
    for (size_t i = 0; i < units.size(); ++i) {
        if (dynamic_cast<Vehicle*>(units[i])) {
            ++count_vehicle;
        } else if (dynamic_cast<Infantry*>(units[i])) {
            ++count_infantry;
        }
        unit_list += units[i]->str();
        if (i < units.size() - 1) {
            unit_list += ",";
        }
    }
    string result = "UnitList[count_vehicle=" + to_string(count_vehicle) +
                    ";count_infantry=" + to_string(count_infantry);
    if (!unit_list.empty()) {
        result += ";" + unit_list;
    }
    result += "]";
    return result;
}

const vector<Unit*>& UnitList::getUnits() const {
    return units;
}
// TerrainElement
TerrainElement::TerrainElement() {}
TerrainElement::~TerrainElement() {}

// Road
void Road::getEffect(Army* army, const Position& terrainPos) {}

// Mountain
void Mountain::getEffect(Army* army, const Position& terrainPos) {
    if (!army) return;

     vector<Unit*> units = army->getUnits();
    

    bool isLiberationArmy = dynamic_cast<LiberationArmy*>(army) != nullptr;
    double radius = isLiberationArmy ? 2.0 : 4.0;
    double expMultiplier = isLiberationArmy ? 0.3 : 0.2;
    double lfMultiplier = isLiberationArmy ? 0.1 : 0.05;

    int deltaLF = 0;
    int deltaEXP = 0;

    for (Unit* unit : units) {
        if (!unit || unit->getQuantity() <= 0) continue;

        Position unitPos = unit->getCurrentPosition();
        double distance = sqrt(pow(terrainPos.getRow() - unitPos.getRow(), 2) +
                              pow(terrainPos.getCol() - unitPos.getCol(), 2));

        if (distance <= radius) {
            int attackScore = unit->getAttackScore();
            if (dynamic_cast<Infantry*>(unit)) {
                deltaEXP += ceil(attackScore * expMultiplier);
            } else if (dynamic_cast<Vehicle*>(unit)) {
                deltaLF -= ceil(attackScore * lfMultiplier);
            }
        }
    }

 
    army->setLF(army->getLF() + deltaLF);
    army->setEXP(army->getEXP() + deltaEXP);


    if (isLiberationArmy) {
        static_cast<LiberationArmy*>(army)->update();
    } else {
        static_cast<ARVN*>(army)->update();
    }
}

// River
void River::getEffect(Army* army, const Position& terrainPos) {
    if (!army) return;
    vector<Unit*> units = army->getUnits();
    for (Unit* unit : units) {
        if (!unit || unit->getQuantity() <= 0) continue;
        Position unitPos = unit->getCurrentPosition();
        double distance = sqrt(pow(terrainPos.getRow() - unitPos.getRow(), 2) +
                              pow(terrainPos.getCol() - unitPos.getCol(), 2));
        if (distance <= 2.0 && dynamic_cast<Infantry*>(unit)) {
            int newQuantity = ceil(unit->getQuantity() * 0.9);
            unit->setQuantity(newQuantity);
        }
    }
    if (dynamic_cast<LiberationArmy*>(army)) {
        static_cast<LiberationArmy*>(army)->update();
    } else {
        static_cast<ARVN*>(army)->update();
    }
}

// Urban
void Urban::getEffect(Army* army, const Position& terrainPos) {
    if (!army) return;
    vector<Unit*> units = army->getUnits();
    bool isLiberationArmy = dynamic_cast<LiberationArmy*>(army) != nullptr;
    double radius = isLiberationArmy ? 5.0 : 3.0;
    int deltaEXP = 0, deltaLF = 0;
    for (Unit* unit : units) {
        if (!unit || unit->getQuantity() <= 0) continue;
        Position unitPos = unit->getCurrentPosition();
        double distance = sqrt(pow(terrainPos.getRow() - unitPos.getRow(), 2) +
                              pow(terrainPos.getCol() - unitPos.getCol(), 2));
        if (Infantry* infantry = dynamic_cast<Infantry*>(unit)) {
            InfantryType type = infantry->getInfantryType();
            if ((isLiberationArmy && (type == SPECIALFORCES || type == REGULARINFANTRY)) ||
                (!isLiberationArmy && type == REGULARINFANTRY)) {
                int attackScore = infantry->getAttackScore();
                double multiplier = isLiberationArmy ? (2.0 / distance) : (1.5 / distance);
                deltaEXP += ceil(attackScore * multiplier);
            }
        } else if (isLiberationArmy && dynamic_cast<Vehicle*>(unit)) {
            Vehicle* vehicle = static_cast<Vehicle*>(unit);
            if (vehicle->getVehicleType() == ARTILLERY && distance <= 2.0) {
                deltaLF -= ceil(vehicle->getAttackScore() * 0.5);
            }
        }
    }
    army->setLF(army->getLF() + deltaLF);
    army->setEXP(army->getEXP() + deltaEXP);
    if (isLiberationArmy) {
        static_cast<LiberationArmy*>(army)->update();
    } else {
        static_cast<ARVN*>(army)->update();
    }
}

// Fortification
void Fortification::getEffect(Army* army, const Position& terrainPos) {
    if (!army) return;
    vector<Unit*> units = army->getUnits();
    bool isLiberationArmy = dynamic_cast<LiberationArmy*>(army) != nullptr;
    int deltaLF = 0, deltaEXP = 0;
    for (Unit* unit : units) {
        if (!unit || unit->getQuantity() <= 0) continue;
        Position unitPos = unit->getCurrentPosition();
        double distance = sqrt(pow(terrainPos.getRow() - unitPos.getRow(), 2) +
                              pow(terrainPos.getCol() - unitPos.getCol(), 2));
        if (distance <= 2.0) {
            int attackScore = unit->getAttackScore();
            double multiplier = isLiberationArmy ? -0.2 : 0.2;
            if (dynamic_cast<Infantry*>(unit)) {
                deltaEXP += ceil(attackScore * multiplier);
            } else if (dynamic_cast<Vehicle*>(unit)) {
                deltaLF += ceil(attackScore * multiplier);
            }
        }
    }
    army->setLF(army->getLF() + deltaLF);
    army->setEXP(army->getEXP() + deltaEXP);
    if (isLiberationArmy) {
        static_cast<LiberationArmy*>(army)->update();
    } else {
        static_cast<ARVN*>(army)->update();
    }
}

// SpecialZone
void SpecialZone::getEffect(Army* army, const Position& terrainPos) {
    if (!army) return;
    vector<Unit*> units = army->getUnits();
    for (Unit* unit : units) {
        if (!unit || unit->getQuantity() <= 0) continue;
        Position unitPos = unit->getCurrentPosition();
        double distance = sqrt(pow(terrainPos.getRow() - unitPos.getRow(), 2) +
                              pow(terrainPos.getCol() - unitPos.getCol(), 2));
        if (distance <= 1.0) {
            unit->setQuantity(0); 
        }
    }
    if (dynamic_cast<LiberationArmy*>(army)) {
        static_cast<LiberationArmy*>(army)->update();
    } else {
        static_cast<ARVN*>(army)->update();
    }
}

// BattleField
BattleField::BattleField(int n_rows, int n_cols, vector<Position*> arrayForest,
    vector<Position*> arrayRiver, vector<Position*> arrayFortification,
    vector<Position*> arrayUrban, vector<Position*> arraySpecialZone,
    vector<Position*> arrayRoad) 
: n_rows(max(1, n_rows)), n_cols(max(1, n_cols)) {
if (n_rows <= 0 || n_cols <= 0) {
n_rows = n_cols = 1;
}
auto isValidPosition = [this, n_rows, n_cols](Position* pos) {
    return pos && pos->getRow() >= 0 && pos->getRow() < n_rows &&
           pos->getCol() >= 0 && pos->getCol() < n_cols;
};
for (Position* pos : arrayForest) {
if (isValidPosition(pos)) {
terrain.push_back({pos, new Mountain()});
}
}
for (Position* pos : arrayRiver) {
if (isValidPosition(pos)) {
terrain.push_back({pos, new River()});
}
}
for (Position* pos : arrayFortification) {
if (isValidPosition(pos)) {
terrain.push_back({pos, new Fortification()});
}
}
for (Position* pos : arrayUrban) {
if (isValidPosition(pos)) {
terrain.push_back({pos, new Urban()});
}
}
for (Position* pos : arraySpecialZone) {
if (isValidPosition(pos)) {
terrain.push_back({pos, new SpecialZone()});
}
}
for (Position* pos : arrayRoad) {
if (isValidPosition(pos)) {
terrain.push_back({pos, new Road()});
}
}
}
BattleField::~BattleField() {
    for (auto& pair : terrain) {
        delete pair.second;
    }
    terrain.clear();
}
string BattleField::str() const {
    return "BattleField[n_rows=" + to_string(n_rows) + ",n_cols=" + to_string(n_cols) + "]";
}

// Army
Army::Army(Unit** unitArray, int size, string name, BattleField* battleField) {
    this->name = name;
    this->battleField = battleField;
    this->LF = 0;
    this->EXP = 0;
    this->unitList = new UnitList(8);
    for (int i = 0; i < size; ++i) {
        unitList->insert(unitArray[i]);
        if (dynamic_cast<Vehicle*>(unitArray[i]))
            LF += unitArray[i]->getAttackScore();
        else if (dynamic_cast<Infantry*>(unitArray[i]))
            EXP += unitArray[i]->getAttackScore();
    }
    LF = min(LF, 1000);
    EXP = min(EXP, 500);
}
Army::~Army() { delete unitList; }
int Army::getLF() const { return LF; }
int Army::getEXP() const { return EXP; }

// LiberationArmy
bool LiberationArmy::isSpecialNumber(int S, int k) {
    vector<int> powers;
    int temp = S;
    while (temp > 0) {
        int maxPow = 0;
        while (pow(k, maxPow + 1) <= temp) ++maxPow;
        int val = pow(k, maxPow);
        for (int p : powers) {
            if (p == val) return false;
        }
        powers.push_back(val);
        temp -= val;
    }
    return temp == 0;
}
vector<Unit*> LiberationArmy::findMinCombination(vector<Unit*> units, int target) {
    if (units.empty()) return {};
    vector<Unit*> result;
    int minScore = INT_MAX;
    int n = units.size();
    for (int mask = 1; mask < (1 << n); ++mask) {
        int score = 0;
        vector<Unit*> temp;
        for (int i = 0; i < n; ++i) {
            if (mask & (1 << i) && units[i] && units[i]->getQuantity() > 0) {
                score += units[i]->getAttackScore();
                temp.push_back(units[i]);
            }
        }
        if (score >= target && score < minScore) { 
            minScore = score;
            result = temp;
        }
    }
    return result;
}
void LiberationArmy::updateIndices() {
    LF = 0;
    EXP = 0;
    for (Unit* unit : unitListCopy) {
        if (unit && unit->getQuantity() > 0) {
            if (dynamic_cast<Vehicle*>(unit)) {
                LF += unit->getAttackScore();
            } else if (dynamic_cast<Infantry*>(unit)) {
                EXP += unit->getAttackScore();
            }
        }
    }
    LF = min(LF, 1000);
    EXP = min(EXP, 500);
}
int LiberationArmy::nearestFibonacci(int n) {
    if (n <= 1) return n;
    int a = 0, b = 1, c;
    while (true) {
        c = a + b;
        if (c >= n) {
            return (c - n < n - b) ? c : b;
        }
        a = b;
        b = c;
    }
}
void LiberationArmy::confiscateEnemyUnits(Army* enemy) {
    if (!enemy || !unitList) return;
    vector<Unit*> enemyUnits = enemy->getUnits();
    for (Unit* unit : enemyUnits) {
        if (unit && unit->getQuantity() > 0) {
            Unit* newUnit = nullptr;
            if (Vehicle* vehicle = dynamic_cast<Vehicle*>(unit)) {
                if (vehicle->getVehicleType() == MORTAR) {
                    newUnit = new Vehicle(unit->getQuantity(), unit->getWeight(), unit->getCurrentPosition(), vehicle->getVehicleType());
                }
            } else if (Infantry* infantry = dynamic_cast<Infantry*>(unit)) {
                if (infantry->getInfantryType() == SNIPER) {
                    newUnit = new Infantry(unit->getQuantity(), unit->getWeight(), unit->getCurrentPosition(), infantry->getInfantryType());
                }
            }
            if (newUnit) {
                bool inserted = unitList->insert(newUnit);
                if (inserted) {
                    unitListCopy.push_back(newUnit);
                } else {
                    delete newUnit;
                }
            }
        }
    }
}
void LiberationArmy::removeUnits(const vector<Unit*>& unitsToRemove) {
    vector<Unit*> newList;
    for (Unit* unit : unitListCopy) {
        bool shouldRemove = false;
        for (Unit* removeUnit : unitsToRemove) {
            if (unit == removeUnit) {
                shouldRemove = true;
                break;
            }
        }
        if (!shouldRemove && unit->getQuantity() > 0) {
            newList.push_back(unit);
        } else {
            unit->setQuantity(0); 
        }
    }
    unitListCopy = newList;
    UnitList* newUnitList = new UnitList(LF + EXP >= 12 ? 12 : 8);
    for (Unit* unit : newList) {
        newUnitList->insert(unit);
    }
    delete unitList;
    unitList = newUnitList;
}
LiberationArmy::LiberationArmy(Unit** unitArray, int size, string name, int dummy)
    : Army(unitArray, size, name, nullptr) {
    if (!unitArray || size <= 0) return;
    unitListCopy.clear();

    LF = 0;
    EXP = 0;
    for (int i = 0; i < size; ++i) {
        if (unitArray[i]) {
            if (dynamic_cast<Vehicle*>(unitArray[i])) {
                LF += unitArray[i]->getAttackScore();
            } else if (dynamic_cast<Infantry*>(unitArray[i])) {
                EXP += unitArray[i]->getAttackScore();
            }
        }
    }
    LF = min(LF, 1000);
    EXP = min(EXP, 500);

    vector<Unit*> copiedUnits;
    for (int i = 0; i < size; ++i) {
        if (!unitArray[i]) continue;
        Unit* newUnit = nullptr;
        if (Vehicle* vehicle = dynamic_cast<Vehicle*>(unitArray[i])) {
            newUnit = new Vehicle(
                vehicle->getQuantity(),
                vehicle->getWeight(),
                vehicle->getCurrentPosition(),
                vehicle->getVehicleType()
            );
        } else if (Infantry* infantry = dynamic_cast<Infantry*>(unitArray[i])) {
            newUnit = new Infantry(
                infantry->getQuantity(),
                infantry->getWeight(),
                infantry->getCurrentPosition(),
                infantry->getInfantryType()
            );
        }
        if (!newUnit) continue;

        bool merged = false;
        for (Unit* existing : copiedUnits) {
            if (Vehicle* v1 = dynamic_cast<Vehicle*>(newUnit)) {
                if (Vehicle* v2 = dynamic_cast<Vehicle*>(existing)) {
                    if (v1->getVehicleType() == v2->getVehicleType()) {
                        existing->setQuantity(existing->getQuantity() + newUnit->getQuantity());
                        delete newUnit;
                        merged = true;
                        break;
                    }
                }
            } else if (Infantry* i1 = dynamic_cast<Infantry*>(newUnit)) {
                if (Infantry* i2 = dynamic_cast<Infantry*>(existing)) {
                    if (i1->getInfantryType() == i2->getInfantryType()) {
                        existing->setQuantity(existing->getQuantity() + newUnit->getQuantity());
                        delete newUnit;
                        merged = true;
                        break;
                    }
                }
            }
        }
        if (!merged) {
            copiedUnits.push_back(newUnit);
            unitListCopy.push_back(newUnit);
        }
    }
    for (Unit* unit : copiedUnits) {
        if (Infantry* infantry = dynamic_cast<Infantry*>(unit)) {
            int originalQuantity = infantry->getQuantity();
            int typeValue = static_cast<int>(infantry->getInfantryType());
            int score = typeValue * 56 + originalQuantity * infantry->getWeight();
            if (typeValue == 4 && infantry->Isperfectsquare(infantry->getWeight()))
                score += 75;
            int personalnumber = infantry->Personalscore(score);
            if (personalnumber > 7)
                infantry->setQuantity(static_cast<int>(ceil(1.2 * originalQuantity)));
            else if (personalnumber < 3)
                infantry->setQuantity(static_cast<int>(ceil(0.9 * originalQuantity)));
        }
    }
    int S = LF + EXP;
    bool isSpecial = false;
    for (int k : {3, 5, 7}) {
        if (isSpecialNumber(S, k)) {
            isSpecial = true;
            break;
        }
    }
    delete unitList;
    unitList = new UnitList(isSpecial ? 12 : 8);
    for (Unit* unit : copiedUnits) {
        unitList->insert(unit);
    }
}

LiberationArmy::LiberationArmy(const Unit** unitArray, int size, string name, BattleField* battleField)
    : Army(const_cast<Unit**>(unitArray), size, name, battleField) {
    if (!unitArray || size <= 0) return;
    unitListCopy.clear();
    for (int i = 0; i < size; ++i) {
        unitListCopy.push_back(const_cast<Unit*>(unitArray[i]));
    }
    for (Unit* unit : unitListCopy) {
        if (unit) {
            int oldQuantity = unit->getQuantity();
            int newQuantity = nearestFibonacci(oldQuantity);
            unit->setQuantity(newQuantity);
        }
    }
    updateIndices();
    int S = LF + EXP;
    bool isSpecial = false;
    for (int k : {3, 5, 7}) {
        if (isSpecialNumber(S, k)) {
            isSpecial = true;
            break;
        }
    }
    delete unitList;
    unitList = new UnitList(isSpecial ? 12 : 8);
    for (int i = 0; i < size; ++i) {
        if (unitArray[i]) {
            unitList->insert(const_cast<Unit*>(unitArray[i]));
        }
    }
}
void LiberationArmy::fight(Army* enemy, bool defense) {
    if (!enemy || !unitList || unitListCopy.empty()) return;
    int enemyLF = enemy->getLF();
    int enemyEXP = enemy->getEXP();
    bool battleOccurred = false;

    if (!defense) {
        LF = min(static_cast<int>(LF * 1.5), 1000);
        EXP = min(static_cast<int>(EXP * 1.5), 500);

        vector<Unit*> infantryUnits, vehicleUnits;
        for (Unit* unit : unitListCopy) {
            if (unit && unit->getQuantity() > 0) {
                if (dynamic_cast<Infantry*>(unit)) infantryUnits.push_back(unit);
                else if (dynamic_cast<Vehicle*>(unit)) vehicleUnits.push_back(unit);
            }
        }
        vector<Unit*> combinationA = findMinCombination(infantryUnits, enemyEXP);
        vector<Unit*> combinationB = findMinCombination(vehicleUnits, enemyLF);

       if (!combinationA.empty() && !combinationB.empty()) {
    battleOccurred = true;
    confiscateEnemyUnits(enemy);
    for (Unit* unit : unitListCopy) {
        if (Vehicle* vehicle = dynamic_cast<Vehicle*>(unit)) {
            if (vehicle->getVehicleType() == TRUCK && unit->getCurrentPosition().str() == "(2,2)") {
                unit->setQuantity(16);
            }
        }
    }
    if (!battleField) {
        removeUnits(combinationA);
        removeUnits(combinationB);
    }
    updateIndices();
    enemy->setLF(0);
    enemy->setEXP(0);
    if (ARVN* arvn = dynamic_cast<ARVN*>(enemy)) {
        arvn->getUnitListCopy().clear();
        UnitList* newList = new UnitList(8);
        arvn->setUnitList(newList);
        arvn->update();
    }
}
        else if (!combinationA.empty() && LF >= enemyLF) {
            battleOccurred = true;
            confiscateEnemyUnits(enemy);
            for (Unit* unit : unitListCopy) {
                if (Vehicle* vehicle = dynamic_cast<Vehicle*>(unit)) {
                    if (vehicle->getVehicleType() == TRUCK && unit->getCurrentPosition().str() == "(2,2)") {
                        unit->setQuantity(16);
                    }
                }
            }
if (!battleField) {
        removeUnits(combinationA);}
            for (Unit* unit : vehicleUnits) if (unit) unit->setQuantity(0);
            updateIndices();
            enemy->setLF(0);
            enemy->setEXP(0);
            if (ARVN* arvn = dynamic_cast<ARVN*>(enemy)) {
                arvn->getUnitListCopy().clear();
                UnitList* newList = new UnitList(8);
                arvn->setUnitList(newList);
                arvn->update();
            }
        } else if (!combinationB.empty() && EXP >= enemyEXP) {
            battleOccurred = true;
            confiscateEnemyUnits(enemy);
            for (Unit* unit : unitListCopy) {
                if (Vehicle* vehicle = dynamic_cast<Vehicle*>(unit)) {
                    if (vehicle->getVehicleType() == TRUCK && unit->getCurrentPosition().str() == "(2,2)") {
                        unit->setQuantity(16);
                    }
                }
            }
 if (!battleField) {
        removeUnits(combinationB);}
            for (Unit* unit : infantryUnits) if (unit) unit->setQuantity(0);
            updateIndices();
            enemy->setLF(0);
            enemy->setEXP(0);
            if (ARVN* arvn = dynamic_cast<ARVN*>(enemy)) {
                arvn->getUnitListCopy().clear();
                UnitList* newList = new UnitList(8);
                arvn->setUnitList(newList);
                arvn->update();
            }
        } else {
            for (Unit* unit : unitListCopy) {
                if (unit) {
                    int oldWeight = unit->getWeight();
                    int newWeight = static_cast<int>(ceil(0.9 * oldWeight));
                    unit->setWeight(newWeight);
                }
            }
            updateIndices();
        }
    } else {
        LF = min(static_cast<int>(LF * 1.3), 1000);
        EXP = min(static_cast<int>(EXP * 1.3), 500);
        if (LF >= enemyLF && EXP >= enemyEXP) {
            battleOccurred = true;
        } else {
            for (Unit* unit : unitListCopy) {
                if (unit) {
                    int oldQuantity = unit->getQuantity();
                    int newQuantity = nearestFibonacci(oldQuantity);
                    unit->setQuantity(newQuantity);
                }
            }
            updateIndices();
        }
    }
}
string LiberationArmy::str() const {
    return "LiberationArmy[LF=" + to_string(LF) +
           ",EXP=" + to_string(EXP) +
           ",unitList=" + (unitList ? unitList->str() : "") +
           ",battleField=" + (battleField ? battleField->str() : "") + "]";
}
LiberationArmy::~LiberationArmy() {
   if (!battleField) { 
        for (Unit* unit : unitListCopy) {
            delete unit;
        }
    }
    unitListCopy.clear();
}

// ARVN
void ARVN::updateIndices() {
    LF = 0;
    EXP = 0;
    for (Unit* unit : unitListCopy) {
        if (unit && unit->getQuantity() > 0) {
            if (dynamic_cast<Vehicle*>(unit)) {
                LF += unit->getAttackScore();
            } else if (dynamic_cast<Infantry*>(unit)) {
                EXP += unit->getAttackScore();
            }
        }
    }
    LF = min(LF, 1000);
    EXP = min(EXP, 500);
}
ARVN::ARVN(Unit** unitArray, int size, string name, int dummy)
    : Army(unitArray, size, name, nullptr) {
    if (!unitArray || size <= 0) return;
    unitListCopy.clear();

    vector<Unit*> copiedUnits;
    for (int i = 0; i < size; ++i) {
        if (unitArray[i]) {
            Unit* newUnit = nullptr;
            if (Vehicle* vehicle = dynamic_cast<Vehicle*>(unitArray[i])) {
                newUnit = new Vehicle(
                    vehicle->getQuantity(),
                    vehicle->getWeight(),
                    vehicle->getCurrentPosition(),
                    vehicle->getVehicleType()
                );
            } else if (Infantry* infantry = dynamic_cast<Infantry*>(unitArray[i])) {
                newUnit = new Infantry(
                    infantry->getQuantity(),
                    infantry->getWeight(),
                    infantry->getCurrentPosition(),
                    infantry->getInfantryType()
                );
            }
            if (newUnit) {
                copiedUnits.push_back(newUnit);
                unitListCopy.push_back(newUnit);
            }
        }
    }

    delete unitList;
    unitList = new UnitList(8);
    for (Unit* unit : copiedUnits) {
        unitList->insert(unit);
    }

    updateIndices();
}
ARVN::ARVN(const Unit** unitArray, int size, string name, BattleField* battleField)
    : Army(const_cast<Unit**>(unitArray), size, name, battleField) {
    if (!unitArray || size <= 0) return;
    unitListCopy.clear();
    for (int i = 0; i < size; ++i) {
        unitListCopy.push_back(const_cast<Unit*>(unitArray[i]));
    }
    updateIndices();
}
void ARVN::fight(Army* enemy, bool defense) {
    if (!enemy || !unitList || unitListCopy.empty()) return;
    int enemyLF = enemy->getLF();
    int enemyEXP = enemy->getEXP();
    bool battleOccurred = false;

    if (!defense) {
        battleOccurred = true;
        unitListCopy.clear();
        LF = 0;
        EXP = 0;
        UnitList* newUnitList = new UnitList(8);
        delete unitList;
        unitList = newUnitList;
    } else {
        int preLF = LF;
        int preEXP = EXP;
        enemy->fight(this, false);
        if (LF < preLF || EXP < preEXP || unitListCopy.empty()) {
            battleOccurred = true;
            unitListCopy.clear();
            LF = 0;
            EXP = 0;
            UnitList* newList = new UnitList(8);
            delete unitList;
            unitList = newList;
        } else if (!unitListCopy.empty()) {
            for (Unit* unit : unitListCopy) {
                if (unit) {
                    int oldWeight = unit->getWeight();
                    int newWeight = static_cast<int>(ceil(0.8 * oldWeight));
                    unit->setWeight(newWeight);
                }
            }
            UnitList* newUnitList = new UnitList(8);
            for (Unit* unit : unitListCopy) {
                newUnitList->insert(unit);
            }
            delete unitList;
            unitList = newUnitList;
            updateIndices();
        }
    }
}
string ARVN::str() const {
    return "ARVN[LF=" + to_string(LF) +
           ",EXP=" + to_string(EXP) +
           ",unitList=" + (unitList ? unitList->str() : "") +
           ",battleField=" + (battleField ? battleField->str() : "") + "]";
}
ARVN::~ARVN() {
    if (!battleField) { 
        for (Unit* unit : unitListCopy) {
            delete unit;
        }
    }
    unitListCopy.clear();
}
// Configuration
Configuration::Configuration(const string& config_file_path) {
    eventCode = 0;
    numRows = 10;
    numCols = 8;

    ifstream file(config_file_path);
    if (!file.is_open()) {
        return;
    }

    string line;
    while (getline(file, line)) {
        string newLine;
        for (char c : line) {
            if (!isspace(c)) {
                newLine += c;
            }
        }
        line = newLine;
        if (line.empty()) continue;

        if (line.find("NUM_ROWS=") == 0) {
            numRows = max(1, stoi(line.substr(9)));
        } else if (line.find("NUM_COLS=") == 0) {
            numCols = max(1, stoi(line.substr(9)));
        } else if (line.find("EVENT_CODE=") == 0) {
            eventCode = stoi(line.substr(11)) % 100;
            if (eventCode < 0) eventCode = 0;
        } else if (line.find("ARRAY_FOREST=") == 0) {
            parsePositionArray(line.substr(11), arrayForest);
        } else if (line.find("ARRAY_RIVER=") == 0) {
            parsePositionArray(line.substr(11), arrayRiver);
        } else if (line.find("ARRAY_FORTIFICATION=") == 0) {
            parsePositionArray(line.substr(19), arrayFortification);
        } else if (line.find("ARRAY_URBAN=") == 0) {
            parsePositionArray(line.substr(11), arrayUrban);
        } else if (line.find("ARRAY_SPECIAL_ZONE=") == 0) {
            parsePositionArray(line.substr(18), arraySpecialZone);
        } else if (line.find("ARRAY_ROAD=") == 0) {
            parsePositionArray(line.substr(10), arrayRoad);
        } else if (line.find("UNIT_LIST=") == 0) {
            parseUnitArray(line.substr(10), unitList);
        }
    }
    file.close();
}

Configuration::~Configuration() {
    for (Position* pos : arrayForest) delete pos;
    for (Position* pos : arrayRiver) delete pos;
    for (Position* pos : arrayFortification) delete pos;
    for (Position* pos : arrayUrban) delete pos;
    for (Position* pos : arraySpecialZone) delete pos;
    for (Position* pos : arrayRoad) delete pos;
    for (Unit* unit : unitList) delete unit;
}
void Configuration::parsePositionArray(const string& str, vector<Position*>& positions) {
    string cleanedStr = str;
    while (!cleanedStr.empty() && cleanedStr[0] != '[') {
        cleanedStr = cleanedStr.substr(1);
    }
    if (cleanedStr.size() < 2 || cleanedStr[0] != '[' || cleanedStr.back() != ']') {
        return;
    }
    string content = cleanedStr.substr(1, cleanedStr.size() - 2);
    if (content.empty()) return;

    size_t start = 0;
    while (start < content.size()) {
        size_t end = content.find("),(", start);
        if (end == string::npos) end = content.size();
        string posStr = content.substr(start, end - start);
        if (posStr.front() != '(') posStr = '(' + posStr;
        if (posStr.back() != ')') posStr += ')';
        Position* pos = new Position(posStr);
        if (pos->getRow() >= 0 && pos->getCol() >= 0) {
            positions.push_back(pos);
        } else {
            delete pos;
        }
        start = end + 3;
        if (end == content.size()) break;
    }
}
void Configuration::parseUnitArray(const string& str, vector<Unit*>& units) {
    if (str.size() < 2 || str[0] != '[' || str.back() != ']') return;
    string content = str.substr(1, str.size() - 2);
    if (content.empty()) return;

    vector<Unit*> libUnits, arvnUnits;
    size_t start = 0;
    while (start < content.size()) {
        size_t end = start;
        int parenCount = 0;
        while (end < content.size()) {
            if (content[end] == '(') parenCount++;
            else if (content[end] == ')') parenCount--;
            if (parenCount == 0 && (content[end] == ',' || end == content.size() - 1)) {
                if (end == content.size() - 1) end++;
                break;
            }
            end++;
        }
        if (end == start) break;

        string unitStr = content.substr(start, end - start);
        if (end < content.size() && content[end] == ',') end++;

        size_t nameEnd = unitStr.find('(');
        if (nameEnd == string::npos) {
            start = end;
            continue;
        }
        string name = unitStr.substr(0, nameEnd);
        string params = unitStr.substr(nameEnd + 1, unitStr.size() - nameEnd - 2);

        size_t comma1 = params.find(',');
        if (comma1 == string::npos) {
            start = end;
            continue;
        }
        size_t comma2 = params.find(',', comma1 + 1);
        if (comma2 == string::npos) {
            start = end;
            continue;
        }
        size_t posStart = comma2 + 1;
        size_t posEnd = params.find(')', posStart);
        if (posEnd == string::npos) {
            start = end;
            continue;
        }
        size_t comma3 = params.find(',', posEnd + 1);
        if (comma3 == string::npos) {
            start = end;
            continue;
        }

        int quantity = stoi(params.substr(0, comma1));
        int weight = stoi(params.substr(comma1 + 1, comma2 - comma1 - 1));
        string posStr = params.substr(posStart, posEnd - posStart + 1);
        int armyBelong = stoi(params.substr(comma3 + 1));

        if (posStr.front() != '(' || posStr.back() != ')') {
            start = end;
            continue;
        }
        Position pos(posStr);
        Unit* unit = nullptr;
        if (name == "TANK") unit = new Vehicle(quantity, weight, pos, TANK);
        else if (name == "TRUCK") unit = new Vehicle(quantity, weight, pos, TRUCK);
        else if (name == "MORTAR") unit = new Vehicle(quantity, weight, pos, MORTAR);
        else if (name == "ANTIAIRCRAFT") unit = new Vehicle(quantity, weight, pos, ANTIAIRCRAFT);
        else if (name == "ARMOREDCAR") unit = new Vehicle(quantity, weight, pos, ARMOREDCAR);
        else if (name == "APC") unit = new Vehicle(quantity, weight, pos, APC);
        else if (name == "ARTILLERY") unit = new Vehicle(quantity, weight, pos, ARTILLERY);
        else if (name == "SNIPER") unit = new Infantry(quantity, weight, pos, SNIPER);
        else if (name == "ANTIAIRCRAFTSQUAD") unit = new Infantry(quantity, weight, pos, ANTIAIRCRAFTSQUAD);
        else if (name == "MORTARSQUAD") unit = new Infantry(quantity, weight, pos, MORTARSQUAD);
        else if (name == "ENGINEER") unit = new Infantry(quantity, weight, pos, ENGINEER);
        else if (name == "SPECIALFORCES") unit = new Infantry(quantity, weight, pos, SPECIALFORCES);
        else if (name == "REGULARINFANTRY") unit = new Infantry(quantity, weight, pos, REGULARINFANTRY);

        if (unit) {
            if (armyBelong == 0) libUnits.push_back(unit);
            else arvnUnits.push_back(unit);
            units.push_back(unit);
        }

        start = end;
    }

    this->liberationUnits = libUnits;
    this->ARVNUnits = arvnUnits;
}
string Configuration::str() const {
    string result = "[";
    result += "num_rows=" + to_string(numRows) + ",";
    result += "num_cols=" + to_string(numCols) + ",";

    auto appendArray = [](const vector<Position*>& arr, const string& name) {
        string s = name + "=[";
        for (size_t i = 0; i < arr.size(); ++i) {
            s += arr[i]->str();
            if (i < arr.size() - 1) s += ",";
        }
        s += "]";
        return s;
    };

    result += appendArray(arrayForest, "arrayForest") + ",";
    result += appendArray(arrayRiver, "arrayRiver") + ",";
    result += appendArray(arrayFortification, "arrayFortification") + ",";
    result += appendArray(arrayUrban, "arrayUrban") + ",";
    result += appendArray(arraySpecialZone, "arraySpecialZone") + ",";

    result += "liberationUnits=[";
    for (size_t i = 0; i < liberationUnits.size(); ++i) {
        result += liberationUnits[i]->str();
        if (i < liberationUnits.size() - 1) result += ",";
    }
    result += "],";

    result += "ARVNUnits=[";
    for (size_t i = 0; i < ARVNUnits.size(); ++i) {
        result += ARVNUnits[i]->str();
        if (i < ARVNUnits.size() - 1) result += ",";
    }
    result += "],";

    result += "eventCode=" + to_string(eventCode) + "]";
    return result;
}

// HCMCampaign
HCMCampaign::HCMCampaign(const string& config_file_path) : config(new Configuration(config_file_path)) {
    battleField = new BattleField(
        config->numRows,
        config->numCols,
        config->arrayForest,
        config->arrayRiver,
        config->arrayFortification,
        config->arrayUrban,
        config->arraySpecialZone,
        config->arrayRoad
    );

    liberationArmy = new LiberationArmy(
        (const Unit**)config->getLiberationUnits().data(),
        config->getLiberationUnits().size(),
        "Liberation",
        battleField
    );
    arvn = new ARVN(
        (const Unit**)config->getARVNUnits().data(),
        config->getARVNUnits().size(),
        "ARVN",
        battleField
    );

    positions = config->arrayForest;
    positions.insert(positions.end(), config->arrayRiver.begin(), config->arrayRiver.end());
    positions.insert(positions.end(), config->arrayFortification.begin(), config->arrayFortification.end());
    positions.insert(positions.end(), config->arrayUrban.begin(), config->arrayUrban.end());
    positions.insert(positions.end(), config->arraySpecialZone.begin(), config->arraySpecialZone.end());
    positions.insert(positions.end(), config->arrayRoad.begin(), config->arrayRoad.end());
    units = config->unitList;
}
HCMCampaign::~HCMCampaign() {
    delete config;
    delete battleField;
    delete liberationArmy;
    delete arvn;
}

void HCMCampaign::run() {
    if (!battleField || !liberationArmy || !arvn || !config) return;

    for (const auto& pair : battleField->getTerrain()) {
        if (pair.first && pair.second) {
            pair.second->getEffect(liberationArmy, *pair.first);
            pair.second->getEffect(arvn, *pair.first);
        }
    }

    int eventCode = config->eventCode % 100;
    if (eventCode < 75) {
        liberationArmy->fight(arvn, false);
        arvn->fight(liberationArmy, true);
    } else {
        arvn->fight(liberationArmy, false);
        liberationArmy->fight(arvn, true);
        liberationArmy->fight(arvn, false);
        arvn->fight(liberationArmy, true);
    }

    auto removeWeakUnits = [](Army* army) {
        if (!army) return;
        vector<Unit*> newUnits;
        vector<Unit*> currentUnits = army->getUnits();
        for (Unit* unit : currentUnits) {
            if (unit && unit->getAttackScore() > 5 && unit->getQuantity() > 0) {
                newUnits.push_back(unit);
            }
        }
        UnitList* newList = new UnitList(newUnits.size() <= 8 ? 8 : 12);
        for (Unit* unit : newUnits) {
            if (unit) newList->insert(unit);
        }
        army->setUnitList(newList);

        if (LiberationArmy* libArmy = dynamic_cast<LiberationArmy*>(army)) {
            vector<Unit*>& unitListCopy = libArmy->getUnitListCopy();
            unitListCopy.clear();
            for (Unit* unit : newUnits) {
                if (unit) unitListCopy.push_back(unit);
            }
            libArmy->update();
        } else if (ARVN* arvnArmy = dynamic_cast<ARVN*>(army)) {
            vector<Unit*>& unitListCopy = arvnArmy->getUnitListCopy();
            unitListCopy.clear();
            for (Unit* unit : newUnits) {
                if (unit) unitListCopy.push_back(unit);
            }
            arvnArmy->update();
        }
    };

    removeWeakUnits(liberationArmy);
    removeWeakUnits(arvn);
}

string HCMCampaign::printResult() {
    return "LIBERATIONARMY[LF=" + to_string(liberationArmy->getLF()) +
           ",EXP=" + to_string(liberationArmy->getEXP()) + "]-" +
           "ARVN[LF=" + to_string(arvn->getLF()) +
           ",EXP=" + to_string(arvn->getEXP()) + "]";
}
////////////////////////////////////////////////
/// END OF STUDENT'S ANSWER
////////////////////////////////////////////////