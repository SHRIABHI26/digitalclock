// Digital Clock Application
class DigitalClock {
    constructor() {
        this.cities = [
            { name: 'India (IST)', offset: 5.5 },
            { name: 'New York (EST)', offset: -5 },
            { name: 'London (GMT)', offset: 0 },
            { name: 'Tokyo (JST)', offset: 9 },
            { name: 'Beijing (CST)', offset: 8 },
            { name: 'Sydney (AEST)', offset: 10 }
        ];

        this.monthNames = [
            'January', 'February', 'March', 'April', 'May', 'June',
            'July', 'August', 'September', 'October', 'November', 'December'
        ];

        this.dayNames = [
            'Sunday', 'Monday', 'Tuesday', 'Wednesday', 'Thursday', 'Friday', 'Saturday'
        ];

        this.init();
        this.startClock();
    }

    init() {
        this.updateDate();
        this.updateLocalTime();
        this.generateCalendar();
        this.updateWorldClock();
    }

    startClock() {
        setInterval(() => {
            this.updateLocalTime();
            this.updateWorldClock();
        }, 1000);
    }

    updateDate() {
        const now = new Date();
        const dayName = this.dayNames[now.getDay()];
        const monthName = this.monthNames[now.getMonth()];
        const day = now.getDate();
        const year = now.getFullYear();

        document.getElementById('current-date').textContent =
            `${dayName}, ${monthName} ${day}, ${year}`;
    }

    updateLocalTime() {
        const now = new Date();
        const hours = String(now.getHours()).padStart(2, '0');
        const minutes = String(now.getMinutes()).padStart(2, '0');
        const seconds = String(now.getSeconds()).padStart(2, '0');

        document.getElementById('local-time').textContent = `${hours}:${minutes}:${seconds}`;
    }

    generateCalendar() {
        const now = new Date();
        const year = now.getFullYear();
        const month = now.getMonth();
        const today = now.getDate();

        const calendar = document.getElementById('calendar');
        calendar.innerHTML = '';

        // Calendar header
        const header = document.createElement('div');
        header.className = 'calendar-header';
        header.textContent = `${this.monthNames[month]} ${year}`;
        calendar.appendChild(header);

        // Calendar grid
        const grid = document.createElement('div');
        grid.className = 'calendar-grid';

        // Day names
        const dayNames = ['Sun', 'Mon', 'Tue', 'Wed', 'Thu', 'Fri', 'Sat'];
        dayNames.forEach(day => {
            const dayElement = document.createElement('div');
            dayElement.className = 'day-name';
            dayElement.textContent = day;
            grid.appendChild(dayElement);
        });

        // Get first day of month and total days
        const firstDay = new Date(year, month, 1).getDay();
        const daysInMonth = new Date(year, month + 1, 0).getDate();

        // Empty cells for days before first day
        for (let i = 0; i < firstDay; i++) {
            const emptyDay = document.createElement('div');
            emptyDay.className = 'day empty';
            grid.appendChild(emptyDay);
        }

        // Days of the month
        for (let day = 1; day <= daysInMonth; day++) {
            const dayElement = document.createElement('div');
            dayElement.className = 'day';
            dayElement.textContent = day;

            if (day === today) {
                dayElement.classList.add('today');
            }

            grid.appendChild(dayElement);
        }

        calendar.appendChild(grid);
    }

    updateWorldClock() {
        const worldClock = document.getElementById('world-clock');
        worldClock.innerHTML = '';

        this.cities.forEach(city => {
            const cityElement = document.createElement('div');
            cityElement.className = 'city-time';

            const nameElement = document.createElement('div');
            nameElement.className = 'city-name';
            nameElement.textContent = city.name;

            const timeElement = document.createElement('div');
            timeElement.className = 'city-time-display';
            timeElement.textContent = this.getTimeForOffset(city.offset);

            cityElement.appendChild(nameElement);
            cityElement.appendChild(timeElement);
            worldClock.appendChild(cityElement);
        });
    }

    getTimeForOffset(offsetHours) {
        const now = new Date();
        const utc = now.getTime() + (now.getTimezoneOffset() * 60000);
        const cityTime = new Date(utc + (offsetHours * 3600000));

        const hours = String(cityTime.getHours()).padStart(2, '0');
        const minutes = String(cityTime.getMinutes()).padStart(2, '0');
        const seconds = String(cityTime.getSeconds()).padStart(2, '0');

        return `${hours}:${minutes}:${seconds}`;
    }
}

// Initialize the clock when the page loads
document.addEventListener('DOMContentLoaded', () => {
    new DigitalClock();
});
