#include "router.hpp"
#include <cassert>
int main(){ auto r=pkr::route({"Exam tomorrow","client invoice","none"},{{"school",{"exam"}},{"work",{"client","invoice"}}}); assert(r.size()==3); assert(r[0].category=="school"); assert(r[1].score==2); assert(r[2].category=="uncategorized"); }