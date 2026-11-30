/**
 * ,---------,       ____  _ __
 * |  ,-^-,  |      / __ )(_) /_______________ _____  ___
 * | (  O  ) |     / __  / / __/ ___/ ___/ __ `/_  / / _ \
 * | / ,--´  |    / /_/ / / /_/ /__/ /  / /_/ / / /_/  __/
 *    +------`   /_____/_/\__/\___/_/   \__,_/ /___/\___/
 *
 * Crazyflie control firmware
 *
 * Copyright (C) 2019 Bitcraze AB
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, in version 3.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <http://www.gnu.org/licenses/>.
 *
 *
 * appchannel_test.c: Demonstrate the appchannel functionality
 */

#include <stdint.h>
#include <stddef.h>

#include "app.h"
#include "app_channel.h"
#include "debug.h"

#define DEBUG_MODULE "PHD_CONTROL"

#define PACKET_SIZE 11
#define PACKET_TEST_REQUEST  0x01
#define PACKET_TEST_RESPONSE 0x81


void appMain(void)
{
    uint8_t packet[APPCHANNEL_MTU];
    uint16_t lastSequence = 0;
    bool sequenceInitialized = false;

    DEBUG_PRINT("PhD Control application started\n");

    while (1)
    {
        size_t length = appchannelReceiveDataPacket(
            packet,
            sizeof(packet),
            APPCHANNEL_WAIT_FOREVER
        );

        // Validate packet length
        if (length != PACKET_SIZE)
        {
            continue;
        }

        // Validate packet type
        if (packet[0] != PACKET_TEST_REQUEST)
        {
            continue;
        }

        // Change packet type to response
        packet[0] = PACKET_TEST_RESPONSE;

        // Decode the little-endian sequence number
        uint16_t sequence =
            (uint16_t)packet[1] |
            ((uint16_t)packet[2] << 8);

        // Validate sequence number
        if (sequenceInitialized)
        {
            uint16_t difference =
                (uint16_t)(sequence - lastSequence);

            // Reject duplicated or outdated packets
            if (difference == 0 || difference >= 32768U)
            {
                continue;
            }
        }

        // Store the accepted sequence number
        lastSequence = sequence;
        sequenceInitialized = true;


        // Return the received data to Python
        appchannelSendDataPacket(
            packet,
            PACKET_SIZE
        );
    }
}
