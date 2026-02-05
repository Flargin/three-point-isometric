#ifndef NETWORK_HPP
#define NETWORK_HPP

#include <string>
#include <vector>
#include <cstdint>
#include "raylib.h"

/**
 * Packet that holds input to be sent over the server
 */
struct Packet {
    /** The type of packet being sent. 0 = input packet; 1 = rollback packet */
    uint8_t type = 0;
    /** A vector of every key input in this packet */
    std::vector<int> key_input;
    /** A vector of Vector 2s that represent mouse input every frame */
    std::vector<Vector2> mouse_input;
    /** Number of frames to roll back */
    uint8_t rollback_frames;
};

class Network {
    public:
        /**
         * Network constructor
         * @param ip String representation of the IP address the user is connecting to
         * @param port This user's port
         */
        Network(const std::string ip, const int port) {
            m_ip = ip;
            m_port = port;
        }

        /**
         * Connects two user to one another
         * @param is_host Determines whether this user is the host
         * @return true if successful, otherwise, false
         */
        bool connect(bool is_host) {
            //incomplete
        }

        /**
         * Sends an input packet to the other user
         * @param p The input packet to be sent
         * @return true if successful, otherwise, false
         */
        bool send_input_packet(Packet p) {
            //incomplete
        }

        /** 
         * Sends a rollback request to the other user
         * @param p Packet with number of input frames
         * @return true if successful, otherwise, false
         */
        bool send_rollback_request(Packet p) {
            //incomplete
        }

        /**
         * Recieves a packet from the other user
         * @return A packet with input, otherwise, nullptr
         */
        Packet recieve_packet() {
            //incomplete
        }

    private:
        /** The string representation of the user's IP address */
        std::string m_ip;
        /** The user's port */
        int m_port;
};

#endif //NETWORK_HPP