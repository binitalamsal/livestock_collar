
// Initial map view only.
// Replace these coordinates with your actual project area later.
const map = L.map("map").setView([27.7000, 85.3200], 16);

// Satellite imagery
L.tileLayer(
    "https://server.arcgisonline.com/ArcGIS/rest/services/World_Imagery/MapServer/tile/{z}/{y}/{x}",
    {
        attribution: "Tiles &copy; Esri"
    }
).addTo(map);

// Example animal locations.
// These are TEST coordinates, not real GPS data.
const animals = [
    { id: "Node 01", lat: 27.7005, lng: 85.3205 },
    { id: "Node 02", lat: 27.7010, lng: 85.3220 },
    { id: "Node 03", lat: 27.6990, lng: 85.3190 }
];

// Add markers
animals.forEach(animal => {
    L.marker([animal.lat, animal.lng])
        .addTo(map)
        .bindPopup(animal.id + " (TEST LOCATION)");
});

// Example grazing boundary
const boundary = [
    [27.7015, 85.3185],
    [27.7020, 85.3230],
    [27.6980, 85.3235],
    [27.6975, 85.3190]
];

L.polygon(boundary, {
    color: "#35d17a",
    fillColor: "#35d17a",
    fillOpacity: 0.2
}).addTo(map).bindPopup("Example Grazing Area");

// Animal list
const animalList = document.getElementById("animalList");

animals.forEach(animal => {
    const item = document.createElement("div");
    item.className = "animal";
    item.textContent = animal.id + " — TEST DATA";
    animalList.appendChild(item);
});
