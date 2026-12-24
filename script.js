// Highlight the current navigation page
const currentPage = window.location.pathname.split("/").pop()
    || "index.html";

document.querySelectorAll(".nav-link").forEach(link => {
    const linkPage = link.getAttribute("href");

    if (linkPage === currentPage) {
        link.classList.add("active");
    }
});