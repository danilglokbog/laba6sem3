CREATE TABLE car_models (
    model_id SERIAL PRIMARY KEY,
    brand VARCHAR(50) NOT NULL,
    model_name VARCHAR(50) NOT NULL,
    class VARCHAR(20) CHECK (class IN ('Эконом', 'Комфорт', 'Бизнес', 'Премиум')),
    year INTEGER
);

CREATE TABLE cars (
    car_id SERIAL PRIMARY KEY,
    model_id INTEGER REFERENCES car_models(model_id),
    license_plate VARCHAR(15) UNIQUE,
    color VARCHAR(30),
    status VARCHAR(20) DEFAULT 'inactive'
);

CREATE TABLE drivers (
    driver_id SERIAL PRIMARY KEY,
    car_id INTEGER REFERENCES cars(car_id),
    full_name VARCHAR(100) NOT NULL,
    phone VARCHAR(20) UNIQUE,
    rating DECIMAL(3,2) DEFAULT 5.00,
    status VARCHAR(20) DEFAULT 'offline',
    password_hash VARCHAR(255)
);

CREATE TABLE passengers (
    passenger_id SERIAL PRIMARY KEY,
    full_name VARCHAR(100) NOT NULL,
    phone VARCHAR(20) UNIQUE,
    email VARCHAR(100),
    bonus_points INTEGER DEFAULT 0
);

CREATE TABLE districts (
    district_id SERIAL PRIMARY KEY,
    name VARCHAR(50) UNIQUE,
    zone_coefficient DECIMAL(3,2) DEFAULT 1.0
);

CREATE TABLE trips (
    trip_id SERIAL PRIMARY KEY,
    driver_id INTEGER REFERENCES drivers(driver_id),
    passenger_id INTEGER REFERENCES passengers(passenger_id),
    from_district INTEGER REFERENCES districts(district_id),
    to_district INTEGER REFERENCES districts(district_id),
    distance_km DECIMAL(6,2),
    price DECIMAL(10,2),
    trip_date DATE DEFAULT CURRENT_DATE,
    status VARCHAR(20) DEFAULT 'pending'
);

-- Данные
INSERT INTO car_models VALUES
(1,'Toyota','Camry','Комфорт',2022),
(2,'Mercedes','E-Class','Бизнес',2023),
(3,'BMW','5 Series','Бизнес',2023),
(4,'Hyundai','Solaris','Эконом',2021),
(5,'Kia','Rio','Эконом',2022),
(6,'Mercedes','S-Class','Премиум',2025),
(7,'Volkswagen','Polo','Эконом',2022),
(8,'Skoda','Octavia','Комфорт',2023);

INSERT INTO cars VALUES
(1,1,'А123БВ777','Белый','active'),
(2,2,'К456МН750','Чёрный','active'),
(3,3,'О789ПР199','Серебристый','active'),
(4,4,'Е111СТ777','Жёлтый','maintenance'),
(5,5,'У222ФХ750','Белый','active'),
(6,6,'Х333ЦЧ199','Чёрный','active'),
(7,7,'Ш444ЩЭ777','Серый','inactive'),
(8,8,'Ю555ЯА750','Синий','active');

INSERT INTO drivers VALUES
(1,1,'Иванов Иван Иванович','+79161234567',4.92,'online','hash123'),
(2,2,'Петров Пётр Петрович','+79167654321',4.88,'online','hash456'),
(3,3,'Сидоров Сидор Сидорович','+79169876543',4.95,'offline','hash789'),
(4,4,'Козлов Козьма Козьмич','+79162223344',4.75,'busy','hashabc'),
(5,5,'Волков Волк Волкович','+79165556677',4.82,'online','hashdef'),
(6,6,'Медведев Михаил Михайлович','+79168889900',4.98,'online','hashghi'),
(7,7,'Зайцев Захар Захарович','+79161112233',4.65,'offline','hashjkl'),
(8,8,'Лисов Леонид Леонидович','+79164445566',4.78,'online','hashmno');

INSERT INTO passengers VALUES
(1,'Смирнова Анна Сергеевна','+79261111111','anna@mail.ru',1500),
(2,'Кузнецов Дмитрий Олегович','+79262222222','dmitry@gmail.com',2300),
(3,'Попова Елена Владимировна','+79263333333','elena@yandex.ru',800),
(4,'Соколов Артём Николаевич','+79264444444','artem@mail.ru',3500),
(5,'Новикова Мария Александровна','+79265555555','maria@gmail.com',1200),
(6,'Морозов Павел Игоревич','+79266666666','pavel@yandex.ru',4200),
(7,'Фёдорова Ольга Петровна','+79267777777','olga@mail.ru',950),
(8,'Алексеев Алексей Алексеевич','+79268888888','alex@gmail.com',2800);

INSERT INTO districts VALUES
(1,'Центральный',1.5),
(2,'Северный',1.2),
(3,'Южный',1.1),
(4,'Западный',1.3),
(5,'Восточный',1.2),
(6,'Аэропорт',2.0),
(7,'Пригород',1.8);

INSERT INTO trips VALUES
(1,1,1,1,2,12.5,450,'2025-12-20','completed'),
(2,2,2,3,1,18.3,890,'2025-12-20','completed'),
(3,3,3,2,6,35.7,2100,'2025-12-21','completed'),
(4,1,4,1,4,8.2,380,'2025-12-21','completed'),
(5,5,5,5,3,15.1,520,'2025-12-21','completed'),
(6,6,6,1,6,42.5,3200,'2025-12-22','completed'),
(7,2,7,4,2,9.8,710,'2025-12-22','completed'),
(8,8,8,7,1,28.3,1450,'2025-12-22','completed'),
(9,1,2,2,5,11.2,410,'2025-12-23','completed'),
(10,6,4,1,3,14.6,1680,'2025-12-23','completed'),
(11,3,1,6,7,22.1,1850,'2025-12-23','completed'),
(12,5,6,3,4,7.5,290,'2025-12-24','completed'),
(13,2,8,5,1,19.4,980,'2025-12-24','completed'),
(14,8,3,4,6,31.2,1920,'2025-12-24','completed'),
(15,1,5,1,1,3.2,180,'2025-12-25','in_progress');

SELECT 'Tables created and populated successfully' AS status;
