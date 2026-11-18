#ifndef EVENTUTILS_H
#define EVENTUTILS_H

#define TopCheckP(x) \
if (this->x.has_value() != e->x.has_value()) return false; \
    else if (this->x && e->x)

#define EntryCheckP(x, y) \
if (this->x->y.has_value() != e->x->y.has_value()) return false; \
    else if (this->x->y && e->x->y) \
    if (this->x->y != e->x->y) return false;

#define TopCheckR(x) \
if (this->x.has_value() != e.x.has_value()) return false; \
    else if (this->x && e.x)

#define EntryCheckR(x, y) \
if (this->x->y.has_value() != e.x->y.has_value()) return false; \
    else if (this->x->y && e.x->y) \
    if (this->x->y != e.x->y) return false;

#endif // EVENTUTILS_H
