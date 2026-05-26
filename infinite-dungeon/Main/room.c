struct room {
   int index;
   char name[32];
   char description[1048];
   char secrets[1048];
   char notable_aspects[1048];
   int num_doors;
   float danger_level;

   struct* room one = NULL;
   struct* room two = NULL;
   struct* room three = NULL;
   struct room four = NULL;
};

// (int)index,(str)name,(str)description,(str)secrets,(str)notable aspects,(int)number of doors,(float)danger level

