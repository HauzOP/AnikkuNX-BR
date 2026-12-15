#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <functional>
#include <set>
#include <utility>
#include "html/html.hpp"
#include "sources/registry.hpp"

namespace src {
namespace {
class AssistirAnimesOnline final : public Source {
  public:
    std::string id() const override { return "pt.assistiranimesonline"; }
    std::string name() const override { return "Assistir Animes Online"; }
    std::string defaultBaseUrl() const override { return "https://assistiranimesonline2.net"; }
    std::string lang() const override { return "pt"; }
    http::Headers imageHeaders() const override { return {{"Referer", baseUrl() + "/"}}; }

    Page popular(int page) override { return animeList(baseUrl() + "/animes/" + (page > 1 ? "?page=" + std::to_string(page) : "")); }
    Page latest(int page) override {
        Page p = parseList(baseUrl() + "/episodios/" + (page > 1 ? "?page=" + std::to_string(page) : ""), "a.episode-card");
        // O catálogo da fonte é de animes; os cards de episódios apontam para a página do anime quando disponível.
        if (p.animes.empty()) return popular(page);
        return p;
    }
    Page search(const std::string& q, int page) override {
        return animeList(baseUrl() + "/animes/?q=" + http::urlEncode(q) + (page > 1 ? "&page=" + std::to_string(page) : ""));
    }
    Details details(const std::string& animeUrl) override {
        auto d = fetch(abs(animeUrl));
        Details out;
        out.title = d->selectFirst("h1").text();
        if (out.title.empty()) out.title = d->selectFirst("meta[property=og:title]").attr("content");
        out.thumbnail = d->selectFirst("meta[property=og:image]").attr("content");
        out.description = d->selectFirst("meta[name=description]").attr("content");
        std::set<std::string> seen;
        for (auto& a : d->select("section.episodes-section a.episode[href], a[href*=/episodio/]")) {
            Episode ep;
            ep.url = localUrl(d->absUrl(a, "href"));
            ep.name = a.selectFirst(".episode-title").text();
            if (ep.name.empty()) ep.name = a.text();
            ep.number = number(a.attr("data-number"));
            if (ep.number < 0) ep.number = number(ep.name);
            if (ep.name.empty()) ep.name = "Episódio";
            if (!ep.url.empty() && seen.insert(ep.url).second) out.episodes.push_back(ep);
        }
        std::reverse(out.episodes.begin(), out.episodes.end());
        if (out.episodes.empty() && d->url().find("/episodio/") != std::string::npos) {
            Episode ep; ep.url = localUrl(d->url()); ep.name = out.title; ep.number = number(ep.name);
            out.episodes.push_back(std::move(ep));
        }
        return out;
    }
    std::vector<Video> videos(const std::string& episodeUrl) override {
        std::vector<Video> out;
        std::set<std::string> seenPages;
        auto add = [&](std::string u, const std::string& pageUrl, std::string title) -> bool {
            if (u.empty()) return false;
            u = http::resolve(pageUrl, u);
            if (u.find(".m3u8") == std::string::npos && u.find(".mp4") == std::string::npos) return false;
            if (std::find_if(out.begin(), out.end(), [&](const Video& v) { return v.url == u; }) != out.end()) return false;
            Video v; v.url = u; v.title = title.empty() ? "Player" : title; v.referer = pageUrl;
            out.push_back(std::move(v));
            return true;
        };
        std::function<void(const std::string&, const std::string&, int)> inspect;
        inspect = [&](const std::string& pageUrl, const std::string& referer, int depth) {
            if (depth > 2 || !seenPages.insert(pageUrl).second) return;
            auto r = http::request("GET", pageUrl,
                                   {{"User-Agent", http::DEFAULT_UA},
                                    {"Accept-Language", "pt-BR,pt;q=0.9,en;q=0.7"},
                                    {"Referer", referer.empty() ? baseUrl() + "/" : referer}});
            if (r.status < 200 || r.status >= 300) return;
            std::string finalUrl = r.finalUrl.empty() ? pageUrl : r.finalUrl;
            html::Document page(r.body, finalUrl);
            for (auto& s : page.select("video source[src], source[src], video[src], source[data-src]")) {
                std::string u = s.attr("src"); if (u.empty()) u = s.attr("data-src");
                add(u, finalUrl, s.attr("label"));
            }
            if (depth >= 2) return;
            for (auto& f : page.select("iframe[src], iframe[data-src], iframe[data-lazy-src]")) {
                std::string u = f.attr("data-src"); if (u.empty()) u = f.attr("data-lazy-src"); if (u.empty()) u = f.attr("src");
                u = http::resolve(finalUrl, u);
                if (u.find(".m3u8") != std::string::npos || u.find(".mp4") != std::string::npos) add(u, finalUrl, "Player");
                else if (u.rfind("http", 0) == 0) inspect(u, finalUrl, depth + 1);
            }
        };
        inspect(abs(episodeUrl), baseUrl() + "/", 0);
        if (out.empty()) throw http::Error("Nessun video trovato");
        return out;
    }
  private:
    std::string abs(const std::string& u) const { return http::resolve(baseUrl() + "/", u); }
    std::string localUrl(const std::string& u) const { return http::hostOf(u) == http::hostOf(baseUrl()) ? http::pathOf(u) : u; }
    std::unique_ptr<html::Document> fetch(const std::string& u) const {
        auto r = http::request("GET", u, {{"User-Agent", http::DEFAULT_UA}, {"Accept-Language", "pt-BR,pt;q=0.9,en;q=0.7"}, {"Referer", baseUrl() + "/"}});
        if (r.status < 200 || r.status >= 300) throw http::Error("Erro HTTP " + std::to_string(r.status));
        return std::make_unique<html::Document>(r.body, r.finalUrl.empty() ? u : r.finalUrl);
    }
    Page animeList(const std::string& u) { return parseList(u, "a.anime-card"); }
    Page parseList(const std::string& u, const std::string& selector) {
        auto d = fetch(u); Page p; std::set<std::string> seen;
        for (auto& a : d->select(selector)) {
            Anime an; an.url = localUrl(d->absUrl(a, "href"));
            an.title = a.selectFirst("h3").text(); if (an.title.empty()) an.title = a.selectFirst("strong").text();
            if (an.title.empty()) an.title = a.selectFirst(".episode-copy strong").text();
            if (an.title.empty()) an.title = a.selectFirst(".episode-title").text();
            if (an.title.empty()) an.title = a.attr("aria-label");
            auto img = a.selectFirst("img"); an.thumbnail = img.attr("data-src"); if (an.thumbnail.empty()) an.thumbnail = img.attr("src");
            if (!an.title.empty() && !an.url.empty() && seen.insert(an.url).second) p.animes.push_back(an);
        }
        p.hasNextPage = d->selectFirst("a[rel=next], a.next").valid(); return p;
    }
    static double number(const std::string& s) {
        for (size_t i=0;i<s.size();++i) if (std::isdigit((unsigned char)s[i])) return std::atof(s.c_str()+i);
        return -1;
    }
};
}
std::vector<std::shared_ptr<Source>> makeAssistirAnimesOnlineSource() { return {std::make_shared<AssistirAnimesOnline>()}; }
} // namespace src

