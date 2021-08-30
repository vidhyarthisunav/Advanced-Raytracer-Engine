#include "geombase.h"

class Renderer;

class Geom : public GeomBase {
public:
   int read(int filter_type, const char *filename);
   int render(Renderer *renderer, glm::mat4 rendermat, glm::vec3 cam_pos) const;
   Geom(int filter_type, const char *filename=NULL) { read(filter_type, filename); }

};

