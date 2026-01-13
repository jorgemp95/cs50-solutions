-- Keep a log of any SQL queries you execute as you solve the mystery.

-- Query for crime scene reports on the day of the theft
SELECT description
  FROM crime_scene_reports
 WHERE year = 2024
   AND month = 7
   AND day = 28
   AND street = 'Humphrey Street'; -- Theft took place at 10:15am at the bakery. There are 3 interviews

-- Query for interview reports that mention 'bakery' on the day of the theft
SELECT transcript
  FROM interviews
 WHERE transcript
  LIKE '%bakery%'
   AND year = 2024
   AND month = 7
   AND day = 28; -- Within 10min, the security footage recorded a car getting away
                 -- That morning, the thief withdrew money from the ATM on Leggett Street
                 -- On a phone conversation of less than 10min, the thief mentioned he would take the earliest flight on the 29/7. The ticket was purchased by the person on the other side of the phone.

-- Query to get the license plate and the time of the car that left within 10min the bakery parking lot
SELECT license_plate, hour, minute
  FROM bakery_security_logs
 WHERE year = 2024
   AND month = 7
   AND day = 28
   AND hour = 10
   AND minute BETWEEN 15 AND 25
   AND activity = 'exit'; -- There are 8 cars that left within the timeframe of 10min. Car license identifiable

-- Query to get the bank withdraw transactions that happened that morning on Leggett Street
SELECT account_number, transaction_type, amount
  FROM atm_transactions
 WHERE year = 2024
   AND month = 7
   AND day = 28
   AND atm_location = 'Leggett Street'
   AND transaction_type = 'withdraw'; -- There are 8 withdraw transactions on that day (there is no information of the time) (account number identifiable)

-- Query to get phone calls of less than 10min (600s) that happened on that day
SELECT caller, receiver, duration
  FROM phone_calls
 WHERE year = 2024
   AND month = 7
   AND day = 28
   AND duration < 600; -- There are 77 phone calls of less than 10min on that day (phone no. of both thief and accomplice identifiable)

-- Query to get the destination of the earliest flight on the 29/7
SELECT  city, hour, minute,
  FROM airports AS a
       JOIN flights AS f
       ON a.id = f.destination_airport_id
 WHERE year = 2024
   AND month = 7
   AND day = 29
   AND origin_airport_id =8
       ORDER BY hour ASC, minute ASC
 LIMIT 1; -- The thief flew to New York City at 8.20 on the 29/7 (LGA)

-- Query to get the passengers onboard flight to LGA on the 29/7
SELECT *
  FROM passengers
 WHERE flight_id IN
       (SELECT id
          FROM flights
         WHERE origin_airport_id = 8
           AND destination_airport_id IN
               (SELECT id
                  FROM airports
                 WHERE abbreviation = 'LGA')
           AND year = 2024
           AND month = 7
           AND day = 29
           AND hour = 8
           AND minute = 20); -- Flight id is 36, and there where 8 people on board. Passport identifiable.

-- Query people to check for crosschecks between passport numbers, phone numbers and license plates
SELECT *
  FROM people
 WHERE phone_number IN
       (SELECT caller
          FROM phone_calls
         WHERE year = 2024
           AND month = 7
           AND day = 28
           AND duration < 600)
   AND license_plate IN
       (SELECT license_plate
          FROM bakery_security_logs
         WHERE year = 2024
           AND month = 7
           AND day = 28
           AND hour = 10
           AND minute BETWEEN 15 AND 25
           AND activity = 'exit')
   AND passport_number IN
       (SELECT passport_number
         FROM passengers
        WHERE flight_id IN
                (SELECT id
                   FROM flights
                  WHERE origin_airport_id = 8
                    AND destination_airport_id IN
                        (SELECT id
                           FROM airports
                          WHERE abbreviation = 'LGA')
                    AND year = 2024
                    AND month = 7
                    AND day = 29
                    AND hour = 8
                    AND minute = 20)); -- 3 possible results have been narrowed down. Sofia, Kelsey and Bruce

-- Query to find the bank account of the 3 possible results
SELECT name, account_number
  FROM bank_accounts AS b
       JOIN people AS p
         ON b.person_id = p.id
 WHERE id IN
       (SELECT id
          FROM people
         WHERE phone_number IN
                (SELECT caller
                   FROM phone_calls
                  WHERE year = 2024
                    AND month = 7
                    AND day = 28
                    AND duration < 600)
            AND license_plate IN
                (SELECT license_plate
                    FROM bakery_security_logs
                    WHERE year = 2024
                    AND month = 7
                    AND day = 28
                    AND hour = 10
                    AND minute BETWEEN 15 AND 25
                    AND activity = 'exit')
   AND passport_number IN
       (SELECT passport_number
         FROM passengers
        WHERE flight_id IN
                (SELECT id
                   FROM flights
                  WHERE origin_airport_id = 8
                    AND destination_airport_id IN
                        (SELECT id
                           FROM airports
                          WHERE abbreviation = 'LGA')
                    AND year = 2024
                    AND month = 7
                    AND day = 29
                    AND hour = 8
                    AND minute = 20))) -- The thief is Bruce, id 686048

-- Query to find the phone number of the accomplice
SELECT caller, receiver, duration
  FROM phone_calls
 WHERE year = 2024
   AND month = 7
   AND day = 28
   AND duration < 600
   AND caller IN
       (SELECT phone_number
          FROM people
         WHERE id = 686048);

-- Query to get the name of the accomplice using their bank account
SELECT *
  FROM bank_accounts
 WHERE person_id IN
       (SELECT ID
        FROM people
        WHERE phone_number IN
            (SELECT receiver
                FROM phone_calls
                WHERE year = 2024
                AND month = 7
                AND day = 28
                AND duration < 600
                AND caller IN
                    (SELECT phone_number
                        FROM people
                        WHERE id = 686048))); -- Only one has a bank account number, Robin
