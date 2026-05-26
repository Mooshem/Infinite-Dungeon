struct room {
   int index;
   char name[64];
   char description[1048];
   char secrets[1048];
   char notable_aspects[1048];
   int num_doors;
   float danger_level;

   struct* room up = NULL;
   struct* room right = NULL;
   struct* room down = NULL;
   struct room left = NULL;
};

// (int)index,(str)name,(str)description,(str)secrets,(str)notable aspects,(int)number of doors,(float)danger level

