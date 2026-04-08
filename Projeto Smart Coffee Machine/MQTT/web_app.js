const express = require("express");
const mqtt = require("mqtt");
const path = require("path");
const fs = require("fs");

const app = express();
const port = 3000;

const mqttBroker = "abe74b699035434bb12a9c6bbbb36d9e.s2.eu.hivemq.cloud";
const mqttPort = 8883;
const mqttUsername = "henrique2";
const mqttPassword = "123456789Ht";
const historicChoices = [];

const coffeeFiles = {
    A: "coffeeA_floor",
    B: "coffeeB_floor",
    C: "coffeeC_floor"
};

const mqttClient = mqtt.connect({
    host: mqttBroker,
    port: mqttPort,
    username: mqttUsername,
    password: mqttPassword,
    protocol: 'mqtts',  // Use 'mqtts' for secure MQTT over TLS
});


mqttClient.subscribe("esp32/towebapp30");
mqttClient.subscribe("esp32/mostCapsules30");
mqttClient.on("message", onMessage);


function onMessage(topic, message) {
    const data = JSON.parse(message);
    console.log(`\nReceived message on topic: ${topic}, Data: ${JSON.stringify(data)}`);

    if (topic === "esp32/mostCapsules30") {
        const data = JSON.parse(message.toString());

        // Extract relevant information
        const flag = data.flag;
        const coffeeType = data.coffeeType;

        // Process the received data
        if (flag && coffeeType) {
            console.log(`Received flag. Coffee type: ${coffeeType}`);

            // Determine the floor with the most capsules for the specified coffee type
            const mostCapsulesFloor = determineMostCapsulesFloor(coffeeType);

            // Send a message to the ESP32 with the floor and count of most capsules
            const mostCapsulesMessage = {
                coffeeType: coffeeType,
                mostCapsulesFloor: mostCapsulesFloor,
            };

            publishWithRetry("esp32/mostCapsulesRequest30", JSON.stringify(mostCapsulesMessage), 5, 1000);
        } else {
            console.log('Invalid or incomplete message received.');
        }
    } else {
        // Add the received data to the historicChoices array
        historicChoices.push({
            userID: data.ID,
            coffeeChoice: data["Coffee Choice"],
            totalCoffees: data["Coffee Capsule Number"],
            floor: data.Floor  // Add the floor information
        });

        // Update the corresponding coffee type file
        updateCoffeeFile(data["Coffee Choice"], data["Coffee Capsule Number"], data.Floor);
    }
}



function determineMostCapsulesFloor(coffeeType) {
    let availableCapsules = [];
    let mostCapsulesFloor = 1;

    // Iterate over floors 2 and 3 to find the one with the most capsules
    for (let floor = 2; floor <= 3; floor++) {
        const filePath = `${coffeeFiles[coffeeType]}${floor}.txt`;
        try {
            const data = fs.readFileSync(filePath, 'utf8');
            availableCapsules.push({
                floor: floor,
                capsules: parseInt(data) || 0
            });
        } catch (err) {
            // If the file doesn't exist, consider it as 0 capsules available
            availableCapsules.push({
                floor: floor,
                capsules: 0
            });
        }
    }

    // Find the floor with the most capsules for this coffee type
    const maxCapsulesData = availableCapsules.reduce((max, current) => (current.capsules > max.capsules) ? current : max);
    mostCapsulesFloor = maxCapsulesData.floor;

    return mostCapsulesFloor;
}

function updateCoffeeFile(coffeeType, totalCoffees, floor) {
    const filePath = `${coffeeFiles[coffeeType]}${floor}.txt`;
    fs.writeFile(filePath, totalCoffees.toString(), (err) => {
        if (err) {
            console.error(`Error updating ${coffeeType} file for floor ${floor}: ${err}`);
        } else {
            console.log(`${coffeeType} file for floor ${floor} updated successfully.\n`);
        }
    });
}

function readCoffeeFiles() {
    const coffeeData = {};

    // Loop through coffee types
    Object.keys(coffeeFiles).forEach(coffeeType => {
        coffeeData[coffeeType] = {};

        // Loop through floors
        for (let floor = 1; floor <= 3; floor++) {
            const filePath = `${coffeeFiles[coffeeType]}${floor}.txt`;

            try {
                const data = fs.readFileSync(filePath, 'utf8');
                coffeeData[coffeeType][`floor${floor}`] = parseInt(data) || 0;
                console.log(`Read ${coffeeType} data for floor ${floor}: ${data}`);
            } catch (err) {
                // If the file doesn't exist, create it with initial value 0
                fs.writeFileSync(filePath, '0', 'utf8');
                coffeeData[coffeeType][`floor${floor}`] = 0;
            }
        }
    });

    return coffeeData;
}

function publishWithRetry(topic, message, maxRetries, retryInterval) {
    let retries = 0;

    function publish() {
        mqttClient.publish(topic, message, (err) => {
            if (err) {
                console.error(`Failed to publish message to ${topic}. Retrying...`);
                retries++;

                if (retries <= maxRetries) {
                    // Retry after the specified interval
                    setTimeout(publish, retryInterval);
                } else {
                    console.error(`Maximum number of retries (${maxRetries}) reached. Giving up.`);
                }
            } else {
                console.log(`Published to topic ${topic}: `, message);
            }
        });
    }
    // Start the initial publish attempt
    publish();
}


const coffeeData = readCoffeeFiles();

app.get("/", (req, res) => {
    // Change the path to your 'page.html' file
    const filePath = path.join(__dirname, "page.html");
    res.sendFile(filePath);
});

app.get("/historic-choices", (req, res) => {
    // Read current coffee data from files


    // Determine the floor with the most capsules available for each coffee type
    const mostCapsules = {};
    Object.keys(coffeeFiles).forEach(coffeeType => {
        let availableCapsules = [];
        let chosenFloor = 1; // Default to floor 1 if there are no available capsules

        // Check if the chosen coffee type has 0 capsules available
        if (coffeeData[coffeeType] === 0) {
            // Iterate over floors 2 and 3 to find the one with the most capsules
            for (let floor = 2; floor <= 3; floor++) {
                const filePath = `${coffeeFiles[coffeeType]}${floor}.txt`;
                try {
                    const data = fs.readFileSync(filePath, 'utf8');
                    availableCapsules.push(parseInt(data) || 0);
                } catch (err) {
                    // If the file doesn't exist, consider it as 0 capsules available
                    availableCapsules.push(0);
                }
            }

            // Find the floor with the most capsules for this coffee type
            const maxCapsules = Math.max(...availableCapsules);
            const maxCapsulesFloor = availableCapsules.indexOf(maxCapsules) + 2; // Adjust for floor 2 and 3
            chosenFloor = maxCapsulesFloor;
        }

        mostCapsules[coffeeType] = {
            floor: chosenFloor,
            capsules: coffeeData[coffeeType],
        };
    });
    res.json({ historicChoices: historicChoices, mostCapsules: mostCapsules });
});

app.listen(port, () => {
    console.log(`\nWeb app listening at http://localhost:${port}\n`);
});
