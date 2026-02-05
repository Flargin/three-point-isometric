#ifndef RUNNER_HPP
#define RUNNER_HPP

#include "objects/Object.hpp"
#include <vector>


class Runner {
    public:
        /**
         * Adds an object to the Runner's list of objects to run the code of
         * @param o1 The object to be added to the list
         * @return The object that was just added to the list
         */
        Object *add_object(Object * o1) {
            if(m_objects.empty()) {
                o1->id = total_objects++;
                m_objects.push_back(o1);
                return o1;
            }

            auto it = m_objects.begin();
            while(it != m_objects.end() && o1->priority < (*it)->priority) {
                ++it;
            }

            o1->id = total_objects++;
            m_objects.emplace(it, o1);
            return o1;
        }

        /**
         * Frees the memory of all objects and removes them from the Runner's list of objects.
         */
        void free_objects() {
            while(!m_objects.empty()) {
                delete m_objects.back();
                m_objects.pop_back();
            }
        }

        /** 
         * Runs the step code for every object
         */
        void run_step() {
            for(Object *o : m_objects) {
                o->step();
            }
        }

        /**
         * Runs the draw code for every object
         */
        void run_draw() {
            for(Object *o : m_objects) {
                o->draw(); 
            }
        }

    private:
        /** List of objects that will be run */
        std::vector<Object *> m_objects;
        /** Number of objects added to this Runner instance */
        int total_objects = 0;
};

#endif // PLAYER_HPP