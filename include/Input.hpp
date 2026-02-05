#ifndef INPUT_HPP
#define INPUT_HPP

#include "raylib.h"
#include "objects/Player.hpp"
#include <list>
#include <vector>
#include <array>

class Input {
    /** The maximium number of frames input is stored */
    const int MAX_SIZE = 600;

    public:
        /**
         * Constructor
         * @param p The player object to be rolled back
         */
        Input(Player *p) {
            player = p;
        }

        /**
         * Adds the keys pressed this frame to the list of keys
         */
        void add_key_input() {
            std::list<int> keys_this_frame; 
            
            while(true) {
                const int key = GetKeyPressed();
                
                if(key == 0)
                    break;
                
                keys_this_frame.push_back(key);
            }

            m_keys.push_back(keys_this_frame);

            while(m_keys.size() > MAX_SIZE) {
                m_keys.pop_front();
            }
            
        }

        /**
         * Adds the mouse input this frame to the list of keys
         */
        void add_mouse_input() {
            m_mouse.push_back(GetMouseDelta());

            while(m_mouse.size() > MAX_SIZE) {
                m_mouse.pop_front();
            }
        }

        /**
         * Adds the player state this frame to the list of player states
         */
        void add_player_state() {
            m_player_states.push_back(*player);

            while(m_player_states.size() > MAX_SIZE) {
                m_player_states.pop_front();
            }
        }

        /**
         * Gets a 2D list of key inputs that represent which keys have been recently pressed. Newest keys are in the back of the list and oldest are in the front.
         * @return A 2D list of key inputs representing key inputs.
         */
        std::list<std::list<int>> get_key_input() {
            return m_keys;
        }

        /**
         * Gets a list of 2D Vectors that represent mouse input every frame. Newest inputs are in the back of the list and oldest ones are in the front.
         * @return A list of 2D Vectors representing mouse input.
         */
        std::list<Vector2> get_mouse_input() {
            return m_mouse;
        }

        /**
         * Rolls back the current state of the project by a specified number of frames
         * @param num_frames The number of frames to be rolled back by
         */
        void rollback(const int num_frames) {
            int frames = (num_frames > m_keys.size() - 1) ? m_keys.size() - 1 : num_frames;

            for(int i = 0; i < frames; i++) {
                m_keys.pop_back();
                m_mouse.pop_back();
                m_player_states.pop_back();
            }
            
            *player = m_player_states.back();
        }

    private:
        /** Reference to the playable player object */
        Player *player;
        /** Stores all the relevant key presses */
        std::list<std::list<int>> m_keys;
        /** Stores all the mouse inputs */
        std::list<Vector2> m_mouse;
        /** Stores states of the player object */
        std::list<Player> m_player_states;
};


#endif //INPUT_HPP